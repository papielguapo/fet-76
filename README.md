# FET 76

**Compresor estéreo VST3 para Windows x64, con frontal rack, VU de aguja y skins BLACK / GREY.**

El banner del frontal queda sin nombre. El plugin aparece como **FET 76** en el DAW.

## BLACK

Modo Blacky: frontal negro, knobs principales naranjas e inferiores azules.

![Skin BLACK con knobs naranjas y controles inferiores azules](Preview-Black.png)

## GREY

Modo Bluey: frontal gris, knobs principales azules e inferiores naranjas. El botón único cambia modelo de audio y acabado juntos.

![Skin GREY con knobs azules y controles inferiores naranjas](Preview-Grey.png)

## Descargar e instalar

Descarga el paquete Windows desde [Releases](https://github.com/papielguapo/fet-76/releases/latest). Incluye el VST3, la aplicación independiente y el código.

1. Extrae el ZIP.
2. Copia la carpeta completa `Binaries/FET 76.vst3` a `C:\Program Files\Common Files\VST3` o a otra ruta VST3 que escanee tu DAW.
3. Vuelve a escanear los plugins. También puedes ejecutar `Probar.cmd` para abrir la aplicación independiente.

## Controles

- **Input / Output:** atenuación de −INF a 0, con recorrido no lineal.
- **Attack / Release:** 1 es lento, 7 es rápido.
- **Ratio:** cuatro botones, 4:1, 8:1, 12:1 y 20:1.
- **All mediante Ctrl + clic:** mantén Ctrl y haz clic en cualquiera de los cuatro ratios. Los cuatro quedan pulsados y el modo se mantiene. Otro Ctrl + clic restaura el ratio anterior. Los clics normales no lo desactivan. Se conserva al guardar la sesión; no hay botón All adicional.
- **Comp Off:** desactiva la reducción y conserva el recorrido de ganancia/coloración del prototipo.
- **Power:** apagado equivale a bypass suavizado.
- **VU:** modos GR, IN y OUT. En nivel usa una lectura de pico con referencia visual de 0 VU = −18 dBFS y balística propia; no es un medidor VU calibrado contra el hardware.
- **Franja inferior:** Mix, Trim, HPF de detector y sidechain externo. Sin bus externo conectado, usa el detector interno.
- **Model / Finish:** un solo botón alterna **BLACKY / BLACK** y **BLUEY / GREY**. Cambia simultáneamente el modelo de audio, el frontal y los colores de los knobs. Sustituye a los dos selectores independientes anteriores y funciona también al automatizar el modelo o recuperar una sesión.

All activado:

![Los cuatro ratios pulsados en modo All](Preview-All.png)

## Tamaño y skin

Abre a **640 × 165**, puede reducirse hasta **320 × 83** y guarda el ancho elegido por instancia. Textos, controles y gráficos escalan juntos.

![Interfaz reducida a 320 píxeles de ancho](Preview-Small.png)

La textura metálica y el knob fotorrealista son recursos generados con la herramienta integrada de generación de imágenes. Los aros, colores, indicadores, controles y VU se dibujan en JUCE. Los archivos y prompts están en [Assets](Assets/PROMPTS.txt).

## Alcance del audio

**Es una reconstrucción experimental informada por un estudio estático de CLA-76 V17 con REA y Ghidra. No se ha verificado equivalencia sonora 1:1 con Waves o con un 1176 físico.**

Se recuperaron tablas de calibración de ganancia y constantes temporales distintas por revisión, incluidas tablas para All. Se utilizan en una implementación independiente: detector, combinación de envolventes, knee, filtros de coloración y saturación son propios. Los coeficientes internos observados no garantizan los mismos tiempos efectivos ni la misma transferencia del original. La ganancia se normaliza al ajuste inicial de Blacky; los umbrales intermedios y la curva All son aproximaciones.

No se implementa el ruido Analog 50/60 Hz del original. No carga presets Waves, no requiere Waves para funcionar y no está afiliado a Waves o Universal Audio. No incluye sus binarios, logos o skins.

## Compilar

Requiere Visual Studio con C++/Windows SDK, Git y CMake ≥ 3.22. C++17 y JUCE 8.0.16-security, fijado por commit en CMake.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --target Fet76_VST3 Fet76_Standalone FetDspChecks FetPluginChecks
ctest --test-dir build -C Release --output-on-failure
```

Para usar un JUCE local, añade `-DJUCE_PATH="C:/SDK/JUCE"` al configurar.

## Verificación

- Pruebas DSP de silencio, bypass, mezcla seca, atenuación, Comp Off, dirección del ataque, recuperación y estabilidad finita en 150 combinaciones de frecuencia/modelo/ratio/tiempo.
- Pruebas de Ctrl + clic, enclavamiento de All, restauración del ratio anterior y cuatro botones visibles pulsados.
- Restauración de estado, skin, modelo y tamaño; buses mono/estéreo y sidechain externo.
- Prueba del botón único en ambos sentidos, restauración del modelo y ausencia de los antiguos selectores en la interfaz.
- El antiguo parámetro de skin se conserva como legado para compatibilidad con los estados anteriores; la apariencia actual siempre sigue al modelo.
- pluginval 1.0.4 a nivel 5: **SUCCESS, código de salida 0** con la skin fotorrealista. La revisión 0.1.1 se valida de nuevo con el control unificado.

El validador externo de Steinberg no se ejecutó. No se ha realizado una sesión manual en el DAW del usuario ni validado AAX o macOS.

## Procedencia y licencias

Interfaz y recursos visuales propios; firma personal reutilizada del proyecto [Console Link](https://github.com/papielguapo/console-link). Las observaciones de coeficientes utilizadas se documentan en `Source/RecoveredTables.h`. Los informes y trazas locales del análisis no forman parte del repositorio público.

JUCE conserva su licencia comercial o AGPLv3; consulta [el aviso de licencia](ThirdParty/JUCE-LICENSE.md) antes de distribuir un derivado.

### Skin 0.1.2
Materiales y knobs compartidos con BUS COMP: textura real rotatoria, aros metalicos, frontal con relieve y VU con sombras de cristal.

VU oscuro de BUS COMP con aguja marfil. POWER compacto debajo de GR, IN y OUT.
