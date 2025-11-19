from fastapi import FastAPI
from pessoa2 import Pessoa2
from pessoa2 import PessoaAlt

baseDados = []

app = FastAPI()

urlbase = "/crudMem/"

@app.get(urlbase)
async def listagem():
    if len(baseDados) == 0:
        return {"basedados": "Base em memória vazia"}
    return {"basedados" : baseDados}


@app.post(urlbase)
async def insere(pessoa: Pessoa2):
    achou = False
    for pes in baseDados:
        if pes.id == pessoa.id:
            achou = True
            break
    if achou:
        return {"Pessoa": "Pessoa " + str(pessoa.id) + " não pode ser duplicada na base em memória"}    
    if pessoa.altura != 0:
        pessoa.IMC = pessoa.peso / (pessoa.altura * pessoa.altura) 
    baseDados.append(pessoa)
    return {"message": "Pessoa adicionada com sucesso"}


@app.get(urlbase+"pessoa/{id_pessoa}")
async def consulta(id_pessoa: int):
    achou = False
    for pes in baseDados:
        if pes.id == id_pessoa:
            obj = pes
            achou = True
            break
    if achou:
        return {"Pessoa": obj}
    else:
        return {"Pessoa": "Pessoa " + str(id_pessoa) + " não está na base em memória"}


@app.put(urlbase+"pessoa/{id_pessoa}")
async def altera(id_pessoa: int, pesalt: PessoaAlt):
    achou = False
    for pes in baseDados:
        if pes.id == id_pessoa:
            obj = pes
            index = baseDados.index(obj)
            achou = True
            break
    if achou:
        if pesalt.nome != None:
            obj.nome = pesalt.nome
        if pesalt.altura != None:
            obj.altura = pesalt.altura
        if pesalt.peso != None:
            obj.peso = pesalt.peso
        obj.IMC =  obj.peso / (obj.altura * obj.altura)
        baseDados[index] = obj
    else:
        return {"Pessoa": "Pessoa " + str(id_pessoa) + " não está na base em memória"}
    return {"message": "Pessoa " + str(id_pessoa) + " Alterado com sucesso por PUT"}


@app.delete(urlbase+"pessoa/")
async def apaga(pessoa: Pessoa2):
    achou = False
    for pes in baseDados:
        if pes.id == pessoa.id:
            obj = pes
            achou = True
            break
    if achou:
        baseDados.remove(obj)
    else:
        return {"Pessoa": "Pessoa " + str(pessoa.id) + " não está na base em memória"}
    return {"message": "Pessoa " + str(pessoa.id) + " removido por DELETE (body)"}

@app.delete(urlbase+"pessoa/{id_pessoa}")
async def apaga2(id_pessoa: int):
    achou = False
    for pes in baseDados:
        if pes.id == id_pessoa:
            obj = pes
            achou = True
            break
    if achou:
        baseDados.remove(obj)
    else:
        return {"Pessoa": "Pessoa " + str(id_pessoa) + " não está na base em memória"}
    return {"message": "Pessoa " + str(id_pessoa) + " removido por DELETE (path)"}


# @app.patch(urlbase+"pessoa/{id_pessoa}")
# async def apaga3(id_pessoa: int):
#     achou = False
#     for pes in baseDados:
#         if pes.id == id_pessoa:
#             obj = pes
#             achou = True
#             break
#     if achou:
#         baseDados.remove(obj)
#     else:
#         return {"Pessoa": "Pessoa " + str(id_pessoa) + " não está na base em memória"}
#     return {"message": "Pessoa " + str(id_pessoa) + " removido por DELETE (path)"}


