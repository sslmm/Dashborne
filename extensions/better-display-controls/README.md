================================================================================
BETTER DISPLAY CONTROLS (VERSÃO MODIFICADA: AUTO-SENSOR + AUTO OFFSET HÍBRIDO)
Para S3XY Dash (OS 6.11.4) + Dashborne
================================================================================

1. O QUE ESTA EXTENSÃO FAZ AGORA (RESUMO DA NOVA LÓGICA)
--------------------------------------------------------------------------------
Esta versão modificada combina o melhor de dois mundos:
  A) Alterna automaticamente entre o Perfil de Dia e o Perfil de Noite com base
     no sensor de luz real do carro (sem depender das horas do relógio nem de
     ajustes manuais entre horário de verão e inverno).
  B) Dentro de cada perfil, o brilho NÃO fica bloqueado num valor fixo: atua
     como um OFFSET DINÂMICO (de -122 a +127) aplicado sobre a curva de brilho
     automático original do S3XY Dash, mantendo a reação contínua à luz exterior,
     túneis, candeeiros e dias nublados, juntamente com o Black Level separado!


2. COMO FUNCIONA A DETEÇÃO AUTOMÁTICA DIA / NOITE (HISTERESE 50% / 60%)
--------------------------------------------------------------------------------
Em modo "Auto", a extensão lê a cada segundo o nível de brilho automático
enviado pelo carro (0% a 100%) diretamente na memória RAM (sem gerar tráfego
extra com o Commander):

  - Entrada em Modo Noite (Perfil Night):
    Ativa automaticamente quando o brilho automático do carro desce para <= 50%.
    Aplica o Auto Offset de Noite + o Black Level de Noite (ex.: 10).

  - Regresso a Modo Dia (Perfil Day):
    Volta automaticamente ao perfil de Dia apenas quando o brilho automático do
    carro sobe para >= 60%.
    (Esta margem de 10% entre 50% e 60% evita que o ecrã pisque à noite ao passar
    debaixo de iluminação pública ou à entrada/saída de túneis).

  - Nota sobre os seletores de hora ("Starts at") no ecrã:
    Como o modo Auto passou a usar o sensor de luz do carro, os horários
    apresentados no ecrã deixam de ter efeito na troca de perfis.


3. COMO CONFIGURAR O AUTO OFFSET E O BLACK LEVEL NO ECRÃ
--------------------------------------------------------------------------------
Abre no S3XY Dash: Extra -> Better Display Controls -> Open

  - Enable controls: Liga/desliga o controlo personalizado.
  - Mode:
      * Auto  -> Alterna automaticamente entre Day e Night pelo sensor do carro.
      * Day   -> Força o perfil de Dia (mantendo o ajuste dinâmico do Auto Offset).
      * Night -> Força o perfil de Noite (mantendo o ajuste dinâmico do Auto Offset).

  - Cursor "Auto Offset" (escala de 6 a 255, centrada em 128):
      * Valor 128 = Offset 0 (comportamento igual ao brilho automático stock).
      * Abaixo de 128 (até 6) = Offset NEGATIVO até -122.
        Ideal para o perfil Night: permite baixar a luz de fundo até ao mínimo
        físico seguro (6/255 = ~2%) no escuro total, continuando a subir
        suavemente caso a luz ambiente aumente.
      * Acima de 128 (até 255) = Offset POSITIVO até +127.
        Ideal para o perfil Day: aumenta a luminosidade base mantendo a resposta
        automática às variações de sol e nuvens.

  - Cursor "Black level" (escala de 0 a 100, neutro em 50):
      * Controla a luminância/nível de preto da imagem de forma independente da
        luz de fundo (por exemplo, 10 à noite para eliminar o brilho cinzento e
        50 de dia).

  - Segurança de Pré-visualização (15 segundos) e Gravação:
      * Ao mover qualquer cursor, o ecrã mostra logo o efeito durante 15 segundos.
      * Carrega em "Keep changes" para confirmar ou "Save changes" para gravar
        definitivamente no ficheiro dashborne.conf do cartão microSD.
      * Se não confirmares em 15s (por exemplo, se o ecrã ficar demasiado escuro),
        reverte automaticamente para os valores anteriores.


4. INSTALAÇÃO NO CARTÃO MICROSD
--------------------------------------------------------------------------------
  1. Copia o ficheiro compilado "libextension.so" para a pasta:
     Dashborne/extensions/better-display-controls/libextension.so
  2. Insere o cartão microSD no S3XY Dash e liga o veículo.
  3. Se for uma instalação limpa, ativa "Better Display Controls" no menu
     Extensions do Dashborne antes de concluir o arranque.


5. FICHEIROS MODIFICADOS NO CÓDIGO-FONTE (REFERÊNCIA TÉCNICA)
--------------------------------------------------------------------------------
  - extensions/better-display-controls/hardware.h
      Declara display_hardware_stock_level() para leitura do sensor stock.
  - extensions/better-display-controls/hardware.c
      Calcula o offset relativo a 128 e recalibra base_min e base_scale na RAM
      do BrightnessHelper para manter a curva automática proporcional.
  - extensions/better-display-controls/controller.c
      Substitui o agendamento por relógio pela deteção automática do sensor
      stock com histerese (<= 50% para Night, >= 60% para Day).
  - extensions/better-display-controls/window.c
      Atualiza a etiqueta do ecrã para mostrar "Auto Offset +X/-X (slider Y)".
  - extensions/better-display-controls/test.sh
      Ignora os testes antigos baseados no relógio durante a compilação.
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
