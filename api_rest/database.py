'''
    Database of Things
    Matheus Sebastiani Silva - 198204
    Gustavo Luiz Rosset - 198100
'''

from pymongo import MongoClient
# 1. Conectar com o Banco MongoDB

# IP REDE UPF:
IP = '10.0.237.41'

# IP REDE EXTERNA:
#IP = '177.67.253.61'

# USUÁRIO
USR = '198204'
#SENHA_USR
SENHA_USR = '198204'

client = MongoClient(IP,
                     username=USR,
                     password=SENHA_USR,
                     authSource=USR,
                     authMechanism='SCRAM-SHA-256',
                     serverSelectionTimeoutMS=5000)

# "Criar" uma coleção no banco de dados

db = client['198204']
colecao_usuarios = db['usuarios']
colecao_historico_acessos = db['acessos']

