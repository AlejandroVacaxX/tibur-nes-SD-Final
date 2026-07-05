from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
from fastapi.middleware.cors import CORSMiddleware

app = FastAPI(title="Tiburones API", description="API Intermediaria para Tuxedo")

# Configuración de CORS para permitir solicitudes desde el Frontend
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],  # En producción se debe restringir a la URL del frontend
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

@app.get("/")
async def root():
    return {
        "message": "La API de Tiburones SD está corriendo correctamente.",
        "docs": "Visita /docs para ver la documentación interactiva",
        "frontend": "Recuerda que debes abrir el archivo 'frontend/index.html' en tu navegador para ver la interfaz gráfica"
    }

# Definición del payload exacto dictado en gemini.md
class TiburonPayload(BaseModel):
    opcion_menu: int
    nombre: str = ""
    genero: str = "M"
    etapa: str = ""
    pies: int = 0
    pulgadas: int = 0
    descripcion: str = ""
    id_especie: int = 0

@app.post("/api/operacion-tuxedo")
async def operacion_tuxedo(payload: TiburonPayload):
    """
    Endpoint principal para operaciones CRUD.
    Se comunicará posteriormente con el Backend Legacy en C / PRO*C.
    """
    
    # === SIMULACIÓN DE RESPUESTAS DE TUXEDO ===
    try:
        # INSERT (1)
        if payload.opcion_menu == 1:
            return {
                "status": "success", 
                "message": "Registro insertado exitosamente en Tuxedo", 
                "data": payload
            }
            
        # SELECT (2)
        elif payload.opcion_menu == 2:
            if payload.id_especie <= 0:
                raise HTTPException(status_code=400, detail="Se requiere un id_especie válido para buscar")
            
            # Simulando que encontramos el registro
            payload.nombre = f"Tiburón Simulado #{payload.id_especie}"
            payload.etapa = "Adulto"
            payload.pies = 12
            payload.pulgadas = 4
            payload.descripcion = "Datos simulados desde el middleware Python"
            
            return {
                "status": "success", 
                "message": "Registro recuperado exitosamente", 
                "data": payload
            }
            
        # UPDATE (3)
        elif payload.opcion_menu == 3:
            return {
                "status": "success", 
                "message": "Registro actualizado exitosamente en Tuxedo",
                "data": payload
            }
            
        # DELETE (4)
        elif payload.opcion_menu == 4:
            return {
                "status": "success", 
                "message": f"El registro con ID {payload.id_especie} fue eliminado exitosamente"
            }
            
        else:
            raise HTTPException(status_code=400, detail="opcion_menu inválida. Use 1(Insert), 2(Select), 3(Update) o 4(Delete)")
            
    except Exception as e:
        # Aquí capturaríamos errores reales de Tuxedo
        raise HTTPException(status_code=500, detail=str(e))

if __name__ == "__main__":
    import uvicorn
    # Servidor de desarrollo
    uvicorn.run("main:app", host="0.0.0.0", port=8000, reload=True)
