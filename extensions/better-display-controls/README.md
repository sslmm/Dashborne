================================================================================
BETTER DISPLAY CONTROLS (CUSTOM AUTO-SENSOR MOD) - README
================================================================================

Extensão modificada para S3XY Dash (Dashborne - Stock OS 6.11.4).
Permite o controlo direto do brilho (backlight) e do nível de preto (black level)
com perfis separados para Dia e Noite, alternados automaticamente com base no
sensor de luminosidade do carro (em vez das horas do relógio).


--------------------------------------------------------------------------------
1. COMO FUNCIONA ESTA NOVA LÓGICA
--------------------------------------------------------------------------------
Na versão original da extensão, o modo "Auto" alternava entre Dia e Noite com
base num horário fixo no relógio do aparelho, exigindo ajustes manuais ao longo
do ano (verão/inverno) e ignorando túneis ou garagens.

Nesta versão modificada:
- O modo "Auto" lê a cada segundo o nível de brilho automático enviado pelo
  sistema original (stock) do carro (escala de 0 a 100).
- Não depende do relógio nem de ligação à internet para sincronizar a hora.
- Inclui proteção anti-oscilação (histerese) para evitar que o ecrã pisque ao
  passar sob candeeiros de rua ou à entrada/saída de túneis:
    * Ativa o perfil NIGHT: quando o nível stock desce para <= 25%.
    * Volta ao perfil DAY:   quando o nível stock sobe para >= 35%.


--------------------------------------------------------------------------------
2. CONTROLOS NO ECRÃ (Extra -> Better Display Controls -> Open)
--------------------------------------------------------------------------------
- Enable controls:
  Ativa ou desativa a extensão. Se estiver desativada, o ecrã funciona 100%
  com o comportamento original de fábrica.

- Mode (Auto / Day / Night):
  * Auto:  Alterna automaticamente entre o perfil Day e o perfil Night consoante
           a luz detetada pelo carro (limiares 25% / 35%).
  * Day:   Força manualmente o perfil de Dia.
  * Night: Força manualmente o perfil de Noite.

- Perfis Day e Night (100% personalizáveis pelo utilizador):
  * Brightness (6 a 255): Define a intensidade real da luz de fundo (backlight).
    Permite baixar até ~2% (nível raw 6), muito abaixo do mínimo de fábrica.
    (O nível 0 fica reservado para desligar o ecrã quando o carro adormece).
  * Black level (0 a 100): Controla a luminância/nível de preto da imagem
    (50 é o valor neutro; valores mais baixos como 10 escurecem bastante o
    ecrã para condução noturna).
  * Starts at: Mantido na interface por compatibilidade visual com o ficheiro
    de layout (.ftu), mas ignorado pelo modo Auto nesta versão.

- Pré-visualização segura (15 segundos):
  Ao mover qualquer cursor (Brightness ou Black level), o ecrã aplica logo a
  alteração e seleciona temporariamente esse perfil para pré-visualização.
  Tens 15 segundos para carregar em "Keep changes". Se não confirmares, o ecrã
  reverte automaticamente para os valores anteriores (evitando que o ecrã fique
  ilegível por acidente).

- Save changes / Restore stock:
  * Save changes: Guarda as definições no ficheiro dashborne.conf do cartão SD.
  * Restore stock: Desliga a extensão e repõe imediatamente o controlo de
    brilho e nível de preto originais do S3XY Dash.


--------------------------------------------------------------------------------
3. FICHEIROS MODIFICADOS NO CÓDIGO-FONTE
--------------------------------------------------------------------------------
Para compilar esta versão a partir do repositório original (oliexe/Dashborne):
- Modificados:
    * extensions/better-display-controls/hardware.h
    * extensions/better-display-controls/hardware.c
    * extensions/better-display-controls/controller.c
- Mantidos intactos (originais):
    * model.h, model.c, settings.c, window.c, extension.c, memory.c, assets/

Nota para afinação futura:
Caso pretendas ajustar a sensibilidade da troca automática entre Dia e Noite,
edita os valores "stock_lvl <= 25" e "stock_lvl >= 35" no ficheiro controller.c
antes de compilar.


--------------------------------------------------------------------------------
4. CONFIGURAÇÃO NO CARTÃO MICROSD (dashborne.conf)
--------------------------------------------------------------------------------
As definições são guardadas na raiz do cartão microSD em "dashborne.conf":

  display.enabled          = 0 (desativado) ou 1 (ativo)
  display.mode             = 0 (Auto), 1 (Day), 2 (Night)
  display.day.brightness   = 6 a 255 (padrão: 160)
  display.day.black        = 0 a 100 (padrão: 50)
  display.night.brightness = 6 a 255 (padrão: 16)
  display.night.black      = 0 a 100 (padrão: 50)
  display.day_start        = 420 (mantido apenas por compatibilidade)
  display.night_start      = 1200 (mantido apenas por compatibilidade)

Nota: Todas as alterações no controlador de ecrã são voláteis na memória RAM.
Se removeres o cartão microSD e reiniciares o S3XY Dash, o aparelho volta
imediatamente ao comportamento original de fábrica.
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
