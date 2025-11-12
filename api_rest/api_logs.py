from fastapi import FastAPI, HTTPException
from data_model import Acesso, AcessoAlt
from database import colecao_historico_acessos
from datetime import datetime, timezone

app = FastAPI(title="API para o registro de logs de acesso de TAGs RFID")

# Pega todos os logs relacionados àquela TAG
@app.get("/api/logs/{tag_rfid}")
async def consulta_logs(tag_rfid: str):
    try:
        colecao = list(colecao_historico_acessos.find({"tag" : tag_rfid}, {"_id" : 0, "tag" : 1 ,"nome" : 1, "autorizado" : 1, "ultimoAcesso" : 1}))
        if not colecao:
            raise HTTPException(status_code=404, detail="tag inexistente")

        return colecao

    except Exception as e:
        raise HTTPException(status_code=500, detail="Erro interno")

# Registra um log de acesso na devida coleção
@app.post("/api/logs")
async def criar_log(log: Acesso):
    
    log.ultimoAcesso = datetime.now(timezone.utc)

    try:
        colecao_historico_acessos.insert_one(log.model_dump())
        return {"logs" : "log registrado com sucesso"}
    
    except Exception as e:
        raise HTTPException(status_code=500, detail="Erro ao tentar salvar o log")
    
# Remove todos os logs de acesso    
@app.delete("/api/logs")
async def del_log():
    ret = colecao_historico_acessos.delete_many({})

    if ret.deleted_count == 0:
        raise HTTPException(status_code=404, detail= "NENHUM LOG FOI ENCONTRADO")
    else:
        return{"mensagem": "LOGS DELETADOS COM SUCESSO", "qtd_removida": ret.deleted_count}

    
