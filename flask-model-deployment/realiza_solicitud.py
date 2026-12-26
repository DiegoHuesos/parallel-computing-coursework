import requests
url = "http://localhost:8080/clasificaapi"
respuesta = requests.post(url, json={"frecuencia": 100}, timeout=10)
respuesta.raise_for_status()
print(respuesta.json())
