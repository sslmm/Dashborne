# BETTER DISPLAY CONTROLS (CUSTOM BUILD - TELEMETRY + AUTO OFFSET)


1. O QUE FAZ ESTA VERSAO MODIFICADA?
------------------------------------------------------------------------
Na versao original da extensao, o modo "Auto" mudava entre brilho fixo de
Dia e Noite com base nas horas do relogio. Nesta versao modificada, a
extensao combina duas funcionalidades num sistema hibrido e sem flickering:

  A) Detecao Automatica Dia/Noite pelo Sensor do Carro (Histerese):
     - A extensao le o nivel de luminosidade automatico enviado pelo
       Tesla ao S3XY Dash (0 a 100%) a cada segundo, tanto em Drive como
       em Park e independentemente de os farois estarem ligados.
     - Entra em Perfil NIGHT quando o nivel desce para <= 30%.
     - Volta ao Perfil DAY quando o nivel sobe para >= 40%.
     - A margem de 10% entre 30% e 40% evita que o ecra pisque ao passar
       debaixo de candeeiros ou em transicoes de sombra.

  B) Brilho Dinamico ("Auto Offset") dentro de cada Perfil:
     - O brilho nao fica congelado num valor fixo. O cursor (slider) de
       brilho passa a funcionar como um desvio (offset) aplicado sobre a
       curva automatica do carro, permitindo ir muito alem do limite
       original de +/-40 do S3XY Dash.
     - O ponto neutro (Offset 0) corresponde ao valor 128 no slider.
     - Valores abaixo de 128 (ate 6) aplicam um offset negativo ate -122
       (ideal para conduzir a noite sem encandear, mantendo variacao suave).
     - Valores acima de 128 (ate 255) aplicam um offset positivo ate +127
       (ideal para reforcar a visibilidade sob luz solar intensa).
     - A escala na memoria RAM do driver stock e mantida a 0.0f para
       eliminar qualquer cintilacao (flickering) concorrente.

  C) Nivel de Preto (Black Level) Independente:
     - Cada perfil (Day e Night) mantem o seu proprio valor de Black Level
       (0 a 100, sendo 50 o valor neutro).
     - Ao mudar automaticamente para o perfil Night (<= 30%), aplica de
       imediato o teu Black Level noturno (ex: 10) em conjunto com o
       Auto Offset negativo.


2. COMO CONFIGURAR NO ECRA DO S3XY DASH
------------------------------------------------------------------------
1. Abre o menu Extra (icone da estrela no canto inferior direito) ->
   Better Display Controls -> Open.
2. Toca em "Enable controls" para ativar o controlo personalizado.
3. Garante que o botao "Mode" esta definido como "Mode: Auto" (podes
   tambem selecionar "Mode: Day" ou "Mode: Night" para forcar um perfil).
4. Ajusta os cursores de cada perfil:
   - Auto Offset (slider 6 a 255):
       * 128 = Offset 0 (comportamento automatico original)
       * < 128 = Offset negativo (ex: slider 68 = Auto Offset -60)
       * > 128 = Offset positivo (ex: slider 168 = Auto Offset +40)
   - Black level (0 a 100):
       * 50 = Neutro (recomendado para Dia)
       * 10 = Escurecimento profundo (recomendado para Noite)
   - Nota: Os seletores "Starts at" (horas) permanecem visiveis na
     interface grafica mas sao ignorados pelo modo Auto atual.
5. Sempre que alteras um cursor, tens 15 segundos para confirmar em
   "Keep changes". Caso contrario, o ecra reverte por seguranca.
6. Toca em "Save changes" para gravar definitivamente no cartao microSD.


3. INSTALACAO NO CARTAO MICROSD
------------------------------------------------------------------------
1. Copia o ficheiro compilado "libextension.so" para a pasta:
   Dashborne/extensions/better-display-controls/libextension.so
2. As configuracoes sao guardadas automaticamente na raiz do cartao no
   ficheiro "dashborne.conf" (chaves display.day.brightness,
   display.night.brightness, display.day.black, display.night.black).


4. RESUMO TECNICO DOS FICHEIROS ALTERADOS
------------------------------------------------------------------------
- hardware.h / hardware.c:
  Adicionada a funcao display_hardware_stock_level() para ler o sensor
  de luminosidade automatico do BrightnessHelper. Em display_hardware_apply(),
  calcula target_raw = base_min + (auto_val * base_scale) + (brightness - 128),
  limitado entre 6 e 255, mantendo scale = 0.0f na RAM para evitar flickering.
- controller.c:
  Substituida a logica baseada no relogio local (display_profile_at) pela
  leitura continua do sensor de luz do carro com histerese (<= 30% Night /
  >= 40% Day).
- window.c:
  Atualizada a etiqueta do cursor de brilho para exibir "Auto Offset %+d
  (slider %d)" em tempo real.
- test.sh:
  Ajustado para ignorar os testes unitarios antigos baseados no relogio.
========================================================================





# ORIGINAL README BELLOW:
# Better Display Controls

Direct backlight control and separate day/night profiles for stock OS **6.11.4**.
Enable the extension in Dashborne, continue booting, then open **Extra → Better
Display Controls → Open**.

## Controls

- **Enable controls** previews your selected profile. If Auto has no valid clock,
  it selects Day so the preview takes effect. It starts off on a fresh install.
- **Mode** cycles between Auto, Day and Night. Auto follows the DASH's local clock;
  Day and Night apply a profile manually.
- Each profile has a **Brightness** slider, a **Black level** slider and a start
  time adjustable in 15-minute steps. Day runs until Night starts, including
  schedules that cross midnight.
- Moving a slider immediately previews that profile and selects manual Day or
  Night mode. **Keep changes** confirms and saves it within 15 seconds; otherwise
  the previous settings return. Back also cancels an unconfirmed preview.
- **Save changes** stores other edits in the card's root `dashborne.conf`. Back
  saves these edits too; a failed save keeps the page open for retry.
- **Restore stock** stops the override and restores stock display control.
  Save or Back remembers that choice.

Brightness exposes raw backlight levels **6–255**, bypassing the stock offset and
minimum. The slider floor is at least **2%** (6/255); older saved values below
that floor are raised when loaded. Level zero remains reserved for stock sleep.
The percentage is a fraction of the driver range, not a measured light output.

Black level uses the display engine's luminance control, **0–100**, with 50 neutral.
Lower values darken image levels and can hide shadow detail; this also affects
midtones and highlights. It is not a gamma curve or an adjustment to the LCD's
physical black floor. Lower the backlight first to reduce the glow of black pixels.

Auto waits for a valid DASH clock before applying either profile. Until time is
available, stock controls remain active; the page shows the clock status. The
extension uses the same system local time as the stock UI, including its time-zone
setting, and does not set the clock or require a separate internet connection.

## Configuration

All settings live in `dashborne.conf`:

| Key | Default | Values |
| --- | --- | --- |
| `display.enabled` | `0` | `0` stock controls, `1` override |
| `display.mode` | `0` | `0` Auto, `1` Day, `2` Night |
| `display.day_start` | `420` | Minutes after midnight, 07:00 |
| `display.night_start` | `1200` | Minutes after midnight, 20:00 |
| `display.day.brightness` | `160` | 6–255 |
| `display.night.brightness` | `16` | 6–255 |
| `display.day.black` | `50` | 0–100 |
| `display.night.black` | `50` | 0–100 |

The two start times must differ. Invalid settings fall back to disabled defaults.

## Implementation

The extension checks the stock app and hardware-library fingerprints before
activation. It temporarily changes the brightness helper's in-memory mapping,
so stock automatic-brightness updates and screen wake use the selected raw level.
Stock sleep still turns the backlight off. Restoring the mapping reapplies the
latest brightness requested by the stock controller.

Backlight and luminance changes use `/dev/disp` with readback verification.
The interface is described in the [Allwinner display header](https://github.com/HakumenJean/AllwinnerT113S3/blob/master/drivers/hal/disp2/disp/sunxi_display2.h).
Gamma-table readback returned an error on the tested DASH, so the extension does
not replace its gamma table. Display changes are volatile; settings are stored
only on the microSD card.

While this page is visible, it refreshes the stock display timeout. The native
LCD state governs hardware writes: a nonzero brightness readback does not mean
the panel is on. Preview rollback uses monotonic time, so clock synchronization
cannot extend an unconfirmed adjustment.

A native UI timer checks the clock once per second. Control changes run on the
UI thread, without a polling worker competing with the stock brightness writer.
Unloading removes its timers and hooks and restores the captured display state.

Run `sh extensions/better-display-controls/test.sh` for the local tests. Regenerate
the panel with `python3 extensions/better-display-controls/generate.py` after
editing its layout source.

Testing on 6.11.4 confirmed changes in the PWM hardware registers for brightness
and the output color-conversion registers for black level. Unconfirmed previews
returned to the original brightness and color coefficients after 15 seconds,
and the LCD remained enabled through repeated slider tests. The owner confirmed that
both sliders visibly change the physical screen after the timeout and preview fixes.
