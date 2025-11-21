from fastapi import FastAPI, HTTPException
from data_model import TagRFID, TagRFIDAlt, Acesso, AcessoAlt
from database import colecao_usuarios
from datetime import datetime, timezone
import requests

IP_LOG = "http://172.20.10.2:8001/api/logs"

app = FastAPI(
    title = "API REST de controle de acesso"
)

# Endpoint para verificar se determinada TAG possui acesso ou não. Receberá apenas a TAG da ESP32 via path
@app.get("/api/tags/{tag_RFID}")
async def get_acesso(tag_RFID: str):
    usuario = colecao_usuarios.find_one({"tag" : tag_RFID},
                                        {"_id" : 0, "tag" : 1, "acesso" : 1, "nome" : 1}) # Comando CRUD para nao pegarmos o id

    if not usuario:
    #LOG
        try:
            requests.post(IP_LOG, json={
                "tag": tag_RFID,
                "nome": None,
                "autorizado": False,
                "ultimoAcesso": None
            })
        except Exception as e:
            print("Falha ao enviar log (TAG NAO ENCONTRADA)", e)    
        # antes de dar o raise na HTTPException, chamar o serviço de logs
        raise HTTPException(status_code=404, detail="❌ ID DA TAG NAO ENCONTRADA") # ESP deverá tratar como negado

    resposta = {} # Dicionário que será retornado como resposta para a ESP
    
    if usuario["tag"] is not None:
        resposta["tag"] = usuario["tag"]
    
    if usuario["acesso"] is not None:
        resposta["acesso"] = usuario["acesso"]

    if usuario["nome"] is not None:
        resposta["nome"] = usuario["nome"]

    #LOG
    try:
        requests.post(IP_LOG, json={
            "tag": usuario.get("tag"),
            "nome": usuario.get("nome"),
            "autorizado": usuario.get("acesso")
        })
    except Exception as e:
        print("Falha ao enviar log (ACESSO):", e)

    return resposta

@app.post("/api/tags/")
async def criar_tag(tag: TagRFID):
    if colecao_usuarios.find_one({"tag": tag.tag}):
        raise HTTPException(status_code=409, detail="💥 TAG JA CADASTRADA")
    
    tag.ultimaAtt = datetime.now(timezone.utc)
    colecao_usuarios.insert_one(tag.model_dump()) # 💾 Salva os dados recebidos da ESP no Banco
    
    #LOG
    try:
        requests.post(IP_LOG, json={
            "tag": tag.tag,
            "nome": tag.nome,
            "autorizado": tag.acesso
        })
    except Exception as e:
        print("Falha ao enviar log (CADASTRO):", e)

    return {"mensagem" : "✅ tag cadastrada com sucesso"}

@app.put("/api/tags/{tag_rfid}")
async def altera_tag(tag_rfid: str, tagAlt: TagRFIDAlt):
    # 1. 📡 consultar no banco se essa tag existe
    tag_existe = colecao_usuarios.find_one({"tag": tag_rfid})

    if not tag_existe:
        raise HTTPException(status_code = 404, detail = "TAG NAO ENCONTRADA")
    
    # 2. 🔍 Encontrar a tag no banco
    # 3. ✅ Aplicar as alterações necessárias

    novos_dados = {}

    if tagAlt.nome is not None:
        novos_dados["nome"] = tagAlt.nome
    
    if tagAlt.acesso is not None:
        novos_dados["acesso"] = tagAlt.acesso

    if novos_dados:
        novos_dados["ultimaAtt"] = datetime.now(timezone.utc)
        colecao_usuarios.update_one({"tag" : tag_rfid}, {"$set" : novos_dados})
    else:
        raise HTTPException(status_code=400, detail="FALTA PRESENCA DE CAMPOS")
    
    #LOG
    try:
        requests.post(IP_LOG, json={
            "tag": tag_rfid,
            "nome": novos_dados.get("nome", tag_existe.get("nome")),
            "autorizado": novos_dados.get("acesso", tag_existe.get("acesso"))
        })
    except Exception as e:
        print("Falha ao enviar log (ALTERACAO)", e)

    return {"mensagem" : "ALTERADO COM SUCESSO POR PUT 💋"}

@app.delete("/api/tags/{tag_rfid}")
async def delete_tag(tag_rfid: str):

    tag_existe = colecao_usuarios.find_one({"tag": tag_rfid})

    ret = colecao_usuarios.delete_one({"tag": tag_rfid}) # 🪦 Exclui o dado forçadamente

    if ret.deleted_count == 1:                           # 🤔 O banco possui um atributo que conta a quantidade de coleções excluídas. Caso seja > 0, 👍
        #LOG
        try:
            requests.post(IP_LOG, json={
                "tag": tag_rfid,
                "nome": tag_existe.get("nome") if tag_existe else None,
                "autorizado": False
            })
        except Exception as e:
            print("Falha ao enviar log (DELETE):", e)

        return{"mensagem": " Tag deletada com sucesso", "tag": tag_rfid}
    else:
        raise HTTPException(status_code=404, detail="A TAG NAO FOI ENCONTRADA")
    
@app.delete("/api/tags")
async def delete_all():
    ret = colecao_usuarios.delete_many({})

    if ret.deleted_count == 0:
        raise HTTPException(status_code=404, detail= "NAO HA TAGS PARA SEREM DELETADAS")
    else:
        #LOG
        try:
            requests.post(IP_LOG, json={
                "tag": None, 
                "nome": None,
                "autorizado": False
            })

        except Exception as e:
            print("Falha ao enviar log (DELETAR TUDO):", e)
        return {"mensagem" : "TAGS DELETADAS COM SUCESSO", "qtd_removida": ret.deleted_count}

