# PROMPT PARA GENERACIÓN DE FRONTEND Y CONEXIÓN API

**Rol:**
Actúa como un Desarrollador Frontend Senior y Experto en UX/UI. Tu objetivo es crear una interfaz gráfica web moderna, altamente intuitiva, responsiva y optimizada.

**Contexto del Proyecto:**
Se trata de un sistema distribuido para la gestión de registros ("Tiburones"). El backend ya existe y está orquestado mediante una arquitectura de tres capas: 
1. Frontend (Lo que vas a construir).
2. API Intermediaria en Python (FastAPI).
3. Backend Legacy en C (PRO*C) comunicándose con Oracle Tuxedo y Base de Datos Oracle.

**Requerimientos de Tecnologías:**
- HTML5, CSS3 y JavaScript moderno (ES6+).
- Consumo de API mediante `fetch` o `axios`.

**Requerimientos de UX/UI (De obligatorio cumplimiento):**
1. **Ley de Hick:** Minimizar la carga cognitiva. El menú principal debe tener opciones claras (Insert, Select, Update, Delete). No abrumar al usuario con todos los formularios a la vez.
2. **Ley de Fitts:** Los botones de acción (Guardar, Buscar, Borrar) deben ser grandes, accesibles y estar en áreas predecibles.
3. **Ley de Jakob:** Utilizar patrones de diseño estándar para tablas de datos y formularios.
4. **Feedback Visual:** Implementar estados de carga (spinners o deshabilitación de botones) mientras se espera la respuesta de la API, y mostrar alertas claras (Toast o Modales) para el éxito o los errores de Tuxedo.

**Contrato de la API (Especificación del Backend en Python):**
El Frontend debe comunicarse EXCLUSIVAMENTE con el siguiente endpoint de la API en Python:

- **Endpoint:** `POST http://<IP_DEL_SERVIDOR>:8000/api/operacion-tuxedo`
- **Headers:** `Content-Type: application/json`
- **Payload esperado (JSON):**
  ```json
  {
    "opcion_menu": 1, 
    "nombre": "String", 
    "genero": "M/F",
    "etapa": "String",
    "pies": 0,
    "pulgadas": 0,
    "descripcion": "String",
    "id_especie": 0
  }