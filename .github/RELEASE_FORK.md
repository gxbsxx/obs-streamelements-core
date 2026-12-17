SE.Live **26.12.16.1181** compilado para **OBS 33**, con el arreglo del lienzo vertical: OBS ya no se queda congelado al usar transiciones en él, ni al abrir OBS con esa opción activa, ni al cambiar de escena muy rápido.

> **El SE.Live oficial ya incluye este arreglo** desde noviembre de 2026. Si lo tienes al día, no necesitas esta versión.

### Cómo instalarlo (fácil)
1. Ten instalado SE.Live oficial en OBS 33 (Windows).
2. **Cierra OBS.**
3. Descarga **SE.Live-arreglado.zip** y descomprímelo.
4. Abre **Instalar arreglo.exe** y acepta el permiso de administrador. Guarda una copia del original (`.bak`) y pone el arreglo.
5. Abre OBS.

### A mano
Copia `obs-streamelements-core.dll` (y `.pdb`) en la carpeta donde ya esté ese archivo, eligiendo **Reemplazar**. Guarda antes una copia del original.
- SE.Live nuevo: `C:\ProgramData\obs-studio\plugins\obs-streamelements-core\`
- SE.Live antiguo: `C:\Program Files\obs-studio\obs-plugins\64bit\`

Si actualizas SE.Live con su instalador oficial, se vuelve a poner la versión oficial.

---
**English:** SE.Live 26.12.16.1181 built for OBS 33 (Windows x64), with the vertical-canvas freeze fix. **Official SE.Live has included an equivalent fix since November 2026**, so you don't need this if yours is up to date. Close OBS and run `Instalar arreglo.exe` from the zip, then start OBS. Crash reporting is disabled. This is an unofficial fork; not affiliated with StreamElements.
