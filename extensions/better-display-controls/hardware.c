#include "hardware.h"
#include "model.h"
extern int open(const char *,int,...),read(int,void *,unsigned int),close(int),ioctl(int,unsigned long,...);
extern unsigned long crc32(unsigned long,const unsigned char *,unsigned int);
extern void *dlopen(const char *,int);extern int dlclose(void *);
static void *library,*helper;
static int (*stock_brightness)(const void *);
static int (*screen_on)(const void *);
static int captured,touched,base_min,base_black;
static float base_scale;

/* Telemetria do carro (mudancas e farois em mediumData) */
static const volatile unsigned char *medium_data, *paired_addr, *demo_mode;
static const volatile unsigned short *status_flags;
static int (*is_connected_to)(const void *);

static int word_at(const volatile unsigned char *p, unsigned int offset) {
    return *(const volatile int *)(p + offset);
}

static int fingerprint(const char *path,unsigned int expected_size,unsigned long expected_crc) {
    int f=open(path,0);if(f<0)return 0;
    unsigned char b[4096];unsigned int size=0;unsigned long crc=0;int n;
    while((n=read(f,b,sizeof(b)))>0){size+=(unsigned int)n;if(size>expected_size){close(f);return 0;}crc=crc32(crc,b,(unsigned int)n);}
    close(f);return !n && size==expected_size && crc==expected_crc;
}
static int command(unsigned int op,int value) {
    int f=open("/dev/disp",2);if(f<0)return -1;
    unsigned long a[4]={0,(unsigned long)value,0,0};int result=ioctl(f,op,a);close(f);return result;
}
int display_hardware_bind(const struct dashborne_host *h) {
    if(!fingerprint("/lib/libzkhardware.so",38368,0xb83dc99b) ||
       !fingerprint("/lib/libeasyui.so",826052,0xece0feec))return -1;
    library=dlopen("/lib/libzkhardware.so",2);if(!library)return -1;
    void *(*instance)(void)=h->resolve(library,"_ZN16BrightnessHelper11getInstanceEv");
    stock_brightness=h->resolve(library,"_ZNK16BrightnessHelper13getBrightnessEv");
    screen_on=h->resolve(library,"_ZNK16BrightnessHelper10isScreenOnEv");
    if(!instance||!stock_brightness||!screen_on)return -1;
    helper=instance();if(!helper)return -1;
    int min=*(int *)helper,max=((int *)helper)[1];float scale=*(float *)((char *)helper+12);
    if(min<0||min>254||max!=100||scale<0.009f||scale>2.56f)return -1;

    medium_data = h->resolve(h->official_library, "mediumData");
    paired_addr = h->resolve(h->official_library, "_ZN10InitSystem21commander_paired_addrB5cxx11E");
    status_flags = h->resolve(h->official_library, "_ZN10InitSystem13status_flags_E");
    demo_mode = h->resolve(h->official_library, "_ZN13WdgDataSource16DEMO_MODE_ACTIVEE");
    *(void **)(&is_connected_to) = h->resolve(h->official_library, "_ZN10InitSystem13isConnectedToERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE");

    int raw=command(0x103,0),black=command(0x191,0);
    return raw>=0&&raw<=255&&black>=0&&black<=100?0:-1;
}
int display_hardware_driving_night(void) {
    if(!medium_data || !paired_addr || !status_flags || !demo_mode || !is_connected_to) return -1;
    int connected = !*demo_mode && word_at(paired_addr, 4) > 0 && is_connected_to((const void *)paired_addr) && !(*status_flags & 0x30);
    if(!connected) return -1;
    int gear = word_at(medium_data, 0);
    /* 1 = Reverse, 3 = Drive. Em Park (0) ou Neutral (2) retorna -1 para usar o sensor de brilho */
    if(gear != 1 && gear != 3) return -1;
    unsigned int low = medium_data[0x5e], high = medium_data[0x5f];
    if(low <= 1 && high <= 1) {
        return (low == 1 || high == 1) ? 1 : 0;
    }
    return -1;
}
int display_hardware_stock_level(void) {
    if(!helper || !stock_brightness)return -1;
    int value=stock_brightness(helper);
    if(value<0)value=0;
    if(value>100)value=100;
    return value;
}
int display_hardware_restore(void) {
    if(!touched)return 0;
    *(int *)helper=base_min;*(float *)((char *)helper+12)=base_scale;
    int ok=command(0x190,base_black)>=0 && command(0x191,0)==base_black;
    if(screen_on(helper)) {
        int value=stock_brightness(helper);if(value<0)value=0;if(value>100)value=100;
        int raw=base_min+(int)(value*base_scale);
        if(command(0x102,raw)<0||command(0x103,0)!=raw)ok=0;
    }
    if(ok)touched=captured=0;return ok?0:-1;
}
int display_hardware_apply(int brightness,int black) {
    if(!helper||brightness<DISPLAY_MIN_BRIGHTNESS||brightness>255||black<0||black>100)return -1;
    if(!captured) {
        base_min=*(int *)helper;base_scale=*(float *)((char *)helper+12);base_black=command(0x191,0);
        if(base_black<0||base_black>100)return -1;captured=1;
    }
    touched=1;

    /* Calcula o brilho final com base no nivel automatico do carro + offset (128 = 0) */
    int offset = brightness - 128;
    int auto_val = display_hardware_stock_level();
    if (auto_val < 0) auto_val = 0;

    int target_raw = base_min + (int)(auto_val * base_scale) + offset;
    if (target_raw < DISPLAY_MIN_BRIGHTNESS) target_raw = DISPLAY_MIN_BRIGHTNESS;
    if (target_raw > 255) target_raw = 255;

    /* Mantem scale = 0.0f na RAM para impedir que o driver stock crie flickering */
    *(int *)helper = target_raw;
    *(float *)((char *)helper + 12) = 0.0f;

    if(!screen_on(helper))return 0;

    int current=command(0x103,0),ok=current>=0;
    if(current>=0 && current!=target_raw)
        ok=command(0x102,target_raw)>=0 && command(0x103,0)==target_raw;
    if(command(0x191,0)!=black)ok=(command(0x190,black)>=0 && command(0x191,0)==black) && ok;
    if(!ok){display_hardware_restore();return -1;}return 0;
}
void display_hardware_close(void) {if(!touched&&library){dlclose(library);library=helper=0;}}
