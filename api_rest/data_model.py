from pydantic import BaseModel, Field
from typing import Optional # Para formalizarmos campos opcionais
from datetime import date

class TagRFID(BaseModel):
    
#    id: int = Field(description= "Identificação da tag")
    tag: str = Field(description= "TAG RFID")
    nome: Optional[str] = None # Pode ser str ou None
    acesso: bool = Field(description= "Informa se o acesso é permitido ou não")
    ultimaAtt: Optional[date] = None   # Guarda a data de criação do dado/ultima atualização com POST/PUT. Opcional para que não seja necessário que a ESP envie o dado,
                                # Deixando o controle de datas a cargo da API

class TagRFIDAlt(BaseModel):    # Modelo de dados que será utilizado no PUT
    
    nome: Optional[str] = None        # Pode ser str ou None
    acesso: Optional[bool] = None       # Pode ser bool ou None
    ultimaAtt: Optional[date] = None   # Atualizará o campo para a data e hora em que o dado foi alterado por PUT

class Acesso(BaseModel): # Modelo de dados para guardar o histórico de passadas da TAG

    nome: Optional[str] # Pode ser str ou None
    autorizado: bool = Field(description= "Informa se a TAG é autorizada ou não")
    tag: str = Field(description= "TAG RFID utilizada")
    ultimoAcesso: Optional[date] = None


class AcessoAlt(BaseModel):

    autorizado: Optional[bool] = False
    ultimoAcesso: Optional[date] = False
