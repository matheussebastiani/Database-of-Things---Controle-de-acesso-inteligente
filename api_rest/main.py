from fastapi import FastAPI, HTTPException




app = FastAPI(
    title = "API REST de controle de acesso"
)

@app.get("/api/usuarios")
async def get_usuarios():