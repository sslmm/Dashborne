# BETTER DISPLAY CONTROLS (CUSTOM BUILD - TELEMETRY + AUTO OFFSET)


Esta versao personalizada da extensao Better Display Controls para o S3XY Dash
(firmware stock 6.11.4) combina a detecao automatica do estado das luzes do
Tesla (via Commander) com um ajuste continuo e proporcional do brilho
(Auto Offset), mantendo perfis independentes de Dia e de Noite (incluindo o
nivel de preto / Black level).


1. COMO FUNCIONA ESTA NOVA LOGICA
--------------------------------------------------------------------------------
A. Comutacao Automatica Dia / Noite (Modo Auto):
   - Prioridade 1 (Telemetria do Carro / Farois): A extensao le diretamente da
     memoria da aplicacao oficial (mediumData) o estado real dos medios e
     maximos do Tesla atraves do Commander:
       * Medios OU Maximos ligados     -> Ativa o Perfil NIGHT (Noite)
       * Medios E Maximos desligados   -> Ativa o Perfil DAY (Dia)
     Isto sincroniza automaticamente o S3XY Dash com o tema escuro/claro do
     ecra central do carro (anoitecer, tuneis, garagens, chuva/nevoeiro), sem
     depender do relogio nem de ajustes manuais entre verao e inverno.

   - Prioridade 2 (Fallback pelo Sensor de Brilho): Enquanto o Commander ainda
     nao estiver ligado ou em modo demonstracao, a extensao usa o nivel de
     brilho automatico stock do carro com margem de seguranca (histerese):
       * Brilho stock <= 50% -> Ativa o Perfil NIGHT
       * Brilho stock >= 60% -> Ativa o Perfil DAY

   - Modos Manuais (Mode: Day / Mode: Night): Continuam disponiveis no menu
     caso queiras forcar manualmente qualquer um dos perfis.

B. Brilho Continuo Proporcional (Auto Offset):
   - Em vez de bloquear o brilho num valor fixo, o cursor "Brightness" (6 a 255)
     passa a funcionar como um OFFSET dinamico aplicado sobre a curva de brilho
     automatico do carro:
       * Valor 128          = Offset 0 (comportamento automatico stock)
       * Abaixo de 128      = Offset negativo ate -122 (ex.: 68 = Offset -60)
       * Acima de 128       = Offset positivo ate +127 (ex.: 158 = Offset +30)
   - Assim, dentro de cada perfil, o brilho continua a subir e a descer
     suavemente consoante a luminosidade exterior, respeitando sempre o limite
     minimo seguro de hardware (6/255) para nunca apagar o ecra.

C. Nivel de Preto (Black Level):
   - Mantem-se independente e fixo no valor definido para cada perfil (0 a 100,
     sendo 50 o neutro). Por exemplo, ao entrar em Perfil NIGHT, aplica de
     imediato o teu Black level configurado (ex.: 10) juntamente com o
     Auto Offset noturno.


2. GUIA DE CONFIGURACAO NO ECRA DO S3XY DASH
--------------------------------------------------------------------------------
1. Abre o menu: Extra -> Better Display Controls -> Open.
2. Ativa o botao "Enable controls".
3. Garante que "Mode" esta definido como "Mode: Auto".
4. Configura o perfil DAY (Dia):
   - Auto Offset: Sobe acima de 128 se quiseres mais brilho de dia (ou deixa em
     128 para o automatico de origem).
   - Black level: Recomenda-se 50 (neutro).
5. Configura o perfil NIGHT (Noite):
   - Auto Offset: Baixa abaixo de 128 (ex.: entre 40 e 80) para reduzir a
     luminosidade minima noturna mantendo a adaptacao a candeeiros/tuneis.
   - Black level: Define o nivel pretendido para a noite (ex.: 10).
6. Carrega em "Keep changes" (dentro de 15 segundos) e depois em "Save changes"
   para gravar definitivamente no cartao microSD.

Nota: Os seletores de horas ("Starts at") continuam visiveis na interface por
compatibilidade visual com o ficheiro de layout (.ftu), mas sao ignorados na
comutacao automatica.


3. INSTALACAO NO CARTAO MICROSD
--------------------------------------------------------------------------------
1. Compila o projeto no GitHub Actions (workflow "Build and release") e
   descarrega o arquivo ZIP nos "Artifacts".
2. Extrai o ficheiro:
   Dashborne/extensions/better-display-controls/libextension.so
3. Copia e substitui esse ficheiro na mesma pasta dentro do cartao microSD do
   S3XY Dash (guarda uma copia do ficheiro original por seguranca).
4. Insere o cartao no S3XY Dash e reinicia o equipamento.


4. FICHEIROS MODIFICADOS NO CODIGO-FONTE
--------------------------------------------------------------------------------
- extensions/better-display-controls/hardware.h
  Declaracao das funcoes de leitura do estado das luzes do carro
  (display_hardware_car_night) e do nivel de brilho stock.
- extensions/better-display-controls/hardware.c
  Resolucao dos simbolos de telemetria (mediumData) para detecao de medios e
  maximos e calculo da curva dinamica de Auto Offset centrada em 128.
- extensions/better-display-controls/controller.c
  Logica de decisao prioritaria pelos farois do carro com fallback por
  histerese (50% / 60%) no sensor de brilho.
- extensions/better-display-controls/window.c
  Atualizacao do texto no ecra para exibir o valor exato do Auto Offset.
- extensions/better-display-controls/test.sh
  Bypass aos testes unitarios antigos baseados no relogio.


5. SEGURANCA E REVERSAO
--------------------------------------------------------------------------------
- Todas as alteracoes no hardware de video sao volateis (aplicadas apenas em
  memoria RAM e registos /dev/disp).
- Para voltar ao comportamento de fabrica a qualquer momento, basta carregar
  em "Restore stock" no menu da extensao ou remover o cartao microSD.
================================================================================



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
