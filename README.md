 <link href="style.css"
  <div class="container">
    <h1>README — Triaje Comunitario (Proyecto en C)</h1>
    <p>Breve guía del programa <strong>triaje comunitario</strong> implementado en C. El proyecto captura casos por hora y por prioridad, calcula totales, porcentajes, carga estimada y genera alertas básicas.</p> 
    <h2>Contenido del repositorio</h2>
    <ul>
      <li><code>ods.c</code> — Archivo principal (<em>main</em>) que contiene el menú y la lógica de interacción con el usuario.</li>
      <li><code>triaje1.h</code> — Header con constantes, prototipos y la implementación de las funciones del programa (captura, cálculo, reportes y utilidades).</li>
    </ul>
    <h2>Requisitos</h2>
    <ul>
      <li>Compilador C (por ejemplo <span class="kbd">gcc</span> ( visual studio code).</li>
      <li>Sistema con consola/terminal.</li>
    </ul>
    <h2>Compilación</h2>
    <p>Ejemplo de compilación usando <code>gcc</code>:</p>
    <pre><code>gcc -o triaje ods.c
# o si separaste archivos (si tu header tiene .c equivalente)
# gcc -o triaje ods.c triaje1.c</code></pre>
    <h2>Uso</h2>
    <p>Ejecuta el binario generado:</p>
    <pre><code>./triaje</code></pre>
    <p>Al iniciar verás un menú con opciones:</p>
    <ul>
      <li><strong>1) Capturar casos</strong> — solicitar número de horas (entre 4 y 12) y capturar casos por hora y prioridad.</li>
      <li><strong>2) Reporte porcentajes</strong> — calcula totales por prioridad y muestra porcentajes respecto al total.</li>
      <li><strong>3) Carga y alertas</strong> — calcula tiempo estimado de atención y muestra alertas (umbral 15%).</li>
      <li><strong>4) Tabla de casos</strong> — muestra la tabla con las horas como columnas y prioridades en filas.</li>
      <li><strong>5) Salir</strong> — termina el programa.</li>
    </ul>
    <h2>Constantes importantes</h2>
    <table>
      <thead><tr><th>Constante</th><th>Valor / Significado</th></tr></thead>
      <tbody>
        <tr><td><code>PRIORIDADES</code></td><td>4 — tipos: Emergencia, Urgente, No Urgente, Control</td></tr>
        <tr><td><code>HORAS_MAX</code></td><td>12 — número máximo de horas que el programa soporta</td></tr>
        <tr><td><code>UMBRAL_ALERTA</code></td><td>0.15 — umbral (15%) para emitir alerta por emergencias</td></tr>
      </tbody>
    </table>
    <h2>Descripción de funciones (resumen)</h2>
    <ul>
      <li><code>capturarCasos(int casos[PRIORIDADES][HORAS_MAX], int horas)</code><br>
          Pide al usuario la cantidad de casos por cada prioridad y por cada hora. Usa <code>while</code> y corrige entradas negativas (las ajusta a 0).</li>
      <li><code>calcularTotales(int casos[PRIORIDADES][HORAS_MAX], int totales[PRIORIDADES], int horas)</code><br>
          Suma los casos por prioridad (suma filas de la matriz) y deja el resultado en el array <code>totales</code>.</li>
      <li><code>calcularTotalGeneral(int totales[PRIORIDADES])</code><br>
          Devuelve la suma de todos los totales (suma de las 4 prioridades).</li>
      <li><code>mostrarPorcentajes(int totales[PRIORIDADES], int totalGeneral)</code><br>
          Calcula y muestra el porcentaje que representa cada prioridad respecto al total.</li>
      <li><code>calcularCarga(int casos[PRIORIDADES][HORAS_MAX], int tiempos[PRIORIDADES], int horas)</code><br>
          Multiplica casos por tiempo estimado por prioridad (p. ej. Emergencia = 5 min, Urgente = 15 min, etc.) y suma para obtener la carga total en minutos.</li>
      <li><code>mostrarAlertas(int casos[PRIORIDADES][HORAS_MAX], int totalGeneral, int horas)</code><br>
          Busca la hora con más emergencias, calcula su porcentaje respecto al total y, si supera el umbral (15%), imprime una alerta. También indica la hora con más emergencias.</li>
      <li><code>mostrarReporte(int casos[PRIORIDADES][HORAS_MAX], int horas)</code><br>
          Imprime una tabla con las horas como columnas y prioridades en filas mostrando los valores capturados.</li>
      <li><code>leer_entero_rango(const char *prompt, int min, int max)</code><br>
          Utilidad para leer un entero en rango; valida la entrada y limpia el buffer para evitar bucles infinitos por entradas inválidas.</li>
    </ul>
    <h2>Ejemplo rápido de ejecución</h2>
    <pre><code>===== MENU TRIAJE COMUNITARIO =====
1) Capturar casos
2) Reporte porcentajes
3) Carga y alertas
4) Tabla de casos
5) Salir
Seleccione una opcion (1-5): 1
Ingrese numero de horas (4 a 12): 4
Hora 1:
Casos de EMERGENCIA: 2
Casos URGENTES: 3
Casos NO URGENTES: 1
Casos de CONTROL: 0
... (repetir para cada hora) ...</code></pre>
    <h2>Notas y límites</h2>
    <ul>
      <li>La matriz de datos está limitada a <code>HORAS_MAX</code> (12 horas). No ingresar más horas del permitido.</li>
      <li>Entradas negativas se ajustan a 0 automáticamente.</li>
      <li>Los tiempos por prioridad están hardcodeados en el archivo (ej. 5, 15, 60, 120 minutos). Modifícelos si necesita otros valores.</li>
      <li>El umbral de alerta está definido por <code>UMBRAL_ALERTA</code> (0.15). Cambie la constante si desea otra sensibilidad.</li>
    </ul>
    <h2>Posibles mejoras</h2>
    <ul>
      <li>Separar la implementación en <code>triaje1.c</code> y dejar <code>triaje1.h</code> sólo con prototipos y macros.</li>
      <li>Agregar persistencia (guardar/leer datos a archivo) para conservar registros entre ejecuciones.</li>
      <li>Validación adicional de entradas (evitar textos donde se esperan números) y mensajes más descriptivos.</li>
      <li>Interfaz de salida en CSV para análisis externo.</li>
    </ul>
    <h2>Licencia</h2>
    <p>Este proyecto puede usarse y modificarse libremente. Añade tu propia licencia si requieres restricciones específicas.</p>
    <div class="note">
      <strong>Resumen técnico:</strong> el programa usa arrays estáticos y bucles <code>while</code> para cumplir la condición de diseño; está pensado como ejercicio educativo o prototipo para gestión sencilla de triage en brigadas comunitarias.
    </div>
  </div>
