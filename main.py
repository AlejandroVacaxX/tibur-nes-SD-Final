from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
from typing import Optional
import subprocess
import os




app = FastAPI()

app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# Definimos el modelo de datos que puede recibir la API desde el Frontend
class OperacionTiburon(BaseModel):
    opcion_menu: int          # 1: Insert, 2: Select, 3: Update, 4: Delete
    nombre: Optional[str] = ""
    genero: Optional[str] = ""
    etapa: Optional[str] = ""
    pies: Optional[int] = 0
    pulgadas: Optional[int] = 0
    descripcion: Optional[str] = ""
    id_especie: Optional[int] = 0

@app.post("/api/operacion-tuxedo")
def ejecutar_operacion(payload: OperacionTiburon):
    try:
        entradas_teclado = ""

        # CASO 1: INSERT (Pide 7 datos dentro de empaquetar_datos_insert)
        if payload.opcion_menu == 1:
            entradas_teclado = (
                f"1\n"
                f"{payload.nombre}\n"
                f"{payload.genero}\n"
                f"{payload.etapa}\n"
                f"{payload.pies}\n"
                f"{payload.pulgadas}\n"
                f"{payload.descripcion}\n"
                f"{payload.id_especie}\n"
            )

        # CASO 2: SELECT (Pide solo el nombre)
        elif payload.opcion_menu == 2:
            entradas_teclado = f"2\n{payload.nombre}\n"

        # CASO 3: UPDATE (Pide nombre a buscar y luego el nuevo género)
        elif payload.opcion_menu == 3:
            entradas_teclado = f"3\n{payload.nombre}\n{payload.genero}\n"

        # CASO 4: DELETE (Pide solo el nombre a eliminar)
        elif payload.opcion_menu == 4:
            entradas_teclado = f"4\n{payload.nombre}\n"
            
        else:
            raise HTTPException(status_code=400, detail="Opción de menú no válida (Debe ser de 1 a 4)")

        # Ejecutamos tu binario compilado de C
        proceso = subprocess.Popen(
            ["./client"], # <-- Cambiamos "./mi_cliente_tuxedo" por PATH_BINARIO
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True
        )

        # Inyectamos de golpe toda la ráfaga de 'Enter' simulados que construimos arriba
        stdout, stderr = proceso.communicate(input=entradas_teclado, timeout=5)

        if proceso.returncode != 0:
            raise HTTPException(status_code=500, detail=f"Error en ejecución C. Stdout: {stdout} | Stderr: {stderr}")


        return {
            "status": "success",
            "opcion_ejecutada": payload.opcion_menu,
            "consola_raw": stdout.strip()
        }

    except subprocess.TimeoutExpired:
        proceso.kill()
        raise HTTPException(status_code=504, detail="El cliente Tuxedo tardó demasiado en responder")
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))