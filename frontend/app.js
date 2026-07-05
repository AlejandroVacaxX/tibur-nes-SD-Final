// Configuración de la API
const API_URL = 'http://140.84.178.133:8000/api/operacion-tuxedo';

// DOM
const navItems = document.querySelectorAll('.nav-item');
const viewSections = document.querySelectorAll('.view-section');
const viewTitle = document.getElementById('current-view-title');
const viewSubtitle = document.getElementById('current-view-subtitle');

// Elementos de Feedback Visual
const loader = document.getElementById('loader');
const toastContainer = document.getElementById('toast-container');

// Utilidad para mostrar notificaciones (Toasts)
function showToast(message, type = 'success') {
    const toast = document.createElement('div');
    toast.className = `toast ${type}`;

    const icon = type === 'success' ? 'OK' : 'Error';
    toast.innerHTML = `<span style="font-size: 1.2rem;">${icon}</span> <span>${message}</span>`;

    toastContainer.appendChild(toast);

    // remover despues de 4 segundos
    setTimeout(() => {
        toast.style.animation = 'slideOut 0.3s forwards';
        setTimeout(() => toast.remove(), 300);
    }, 4000);
}

// utilidad para manejar el estado de carga
function setLoading(isLoading) {
    if (isLoading) {
        loader.classList.remove('hidden');
    } else {
        loader.classList.add('hidden');
    }
}

// Navegacion entre vistas 
navItems.forEach(item => {
    item.addEventListener('click', () => {
        // Remover activo de todos
        navItems.forEach(nav => nav.classList.remove('active'));
        viewSections.forEach(view => view.classList.remove('active'));

        // Activar el clickeado
        item.classList.add('active');
        const targetId = item.getAttribute('data-target');
        document.getElementById(targetId).classList.add('active');

        // Actualizar header
        viewTitle.textContent = item.getAttribute('data-title');
        viewSubtitle.textContent = item.getAttribute('data-subtitle');
    });
});

// Función central para comunicarse con el Backend 
async function sendTuxedoOperation(opcion_menu, payloadOverrides = {}) {
    // Payload base según contrato
    const payload = {
        opcion_menu: opcion_menu,
        nombre: "",
        genero: "M",
        etapa: "",
        pies: 0,
        pulgadas: 0,
        descripcion: "",
        id_especie: 0,
        ...payloadOverrides
    };

    setLoading(true);
    try {
        const response = await fetch(API_URL, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify(payload)
        });

        const data = await response.json();

        if (!response.ok) {
            throw new Error(data.detail || data.message || 'Error en la respuesta del servidor Tuxedo');
        }

        showToast('Operación exitosa en Tuxedo', 'success');
        return data;
    } catch (error) {
        console.error("API Error:", error);
        showToast(error.message, 'error');
        throw error;
    } finally {
        setLoading(false);
    }
}


// CONTROLADORES DE LOS FORMULARIOS


// 1. INSERTAR (opcion_menu: 1)
document.getElementById('form-insert').addEventListener('submit', async (e) => {
    e.preventDefault();

    const payload = {
        nombre: document.getElementById('ins_nombre').value,
        genero: document.getElementById('ins_genero').value,
        etapa: document.getElementById('ins_etapa').value,
        pies: parseInt(document.getElementById('ins_pies').value, 10),
        pulgadas: parseInt(document.getElementById('ins_pulgadas').value, 10),
        id_especie: parseInt(document.getElementById('ins_id_especie').value, 10),
        descripcion: document.getElementById('ins_descripcion').value
    };

    try {
        await sendTuxedoOperation(1, payload);
        e.target.reset(); // Limpiar formulario tras éxito
    } catch (error) {
        // Manejado por el Toast
    }
});

// 2. CONSULTAR (opcion_menu: 2)
document.getElementById('form-select').addEventListener('submit', async (e) => {
    e.preventDefault();

    const nombre = document.getElementById('sel_nombre').value;
    const resultsPanel = document.getElementById('select-results');

    try {
        const response = await sendTuxedoOperation(2, { nombre: nombre });

        // El backend de CentOS retorna "consola_raw" con la respuesta directa de C
        resultsPanel.innerHTML = `
            <h3 class="mb-4">Resultado del Servidor C / Tuxedo</h3>
            <pre style="background: rgba(0,0,0,0.4); padding: 1rem; border-radius: 8px; border: 1px solid var(--panel-border); font-family: monospace; white-space: pre-wrap; color: #a7f3d0; text-align: left;">${response.consola_raw}</pre>
        `;
        resultsPanel.classList.remove('hidden');
    } catch (error) {
        resultsPanel.classList.add('hidden');
    }
});

// 3. ACTUALIZAR (opcion_menu: 3)
document.getElementById('form-update').addEventListener('submit', async (e) => {
    e.preventDefault();

    const payload = {
        nombre: document.getElementById('upd_nombre').value,
        genero: document.getElementById('upd_genero').value
    };

    try {
        await sendTuxedoOperation(3, payload);
        e.target.reset();
    } catch (error) {
        // Manejado por el Toast
    }
});

// 4. ELIMINAR (opcion_menu: 4)
document.getElementById('form-delete').addEventListener('submit', async (e) => {
    e.preventDefault();

    const nombre = document.getElementById('del_nombre').value;

    if (confirm(`¿Estás absolutamente seguro de eliminar al tiburón "${nombre}"?`)) {
        try {
            await sendTuxedoOperation(4, { nombre: nombre });
            e.target.reset();
        } catch (error) {
            // Manejado por el Toast
        }
    }
});

