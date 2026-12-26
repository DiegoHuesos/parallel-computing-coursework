import numpy as np
from flask import Flask, request, jsonify, render_template
import pickle
from pathlib import Path


app = Flask(__name__)
model_path = Path(__file__).with_name("modelo.pkl")
if not model_path.exists():
    raise SystemExit("From the repository root, run python flask-model-deployment/creacion_modelo.py first.")
with model_path.open("rb") as source:
    modelo = pickle.load(source)

@app.route('/')
def home():
    return render_template("index.html")

@app.route('/clasificaweb', methods=['POST'])
def clasificaweb():
    entrada = [np.array([int(request.form["frecuencia"])])]
    prediccion = modelo.predict(entrada)
    resultado = ""
    if prediccion[0] == 0:
        resultado = "Sano"
    else:
        resultado = "Taquicardia"
    return render_template('index.html', clasificacion=resultado)

@app.route('/clasificaapi', methods=['POST'])
def clasificaapi():
    entrada = request.get_json(force=True)
    prediccion = modelo.predict([np.array([int(entrada["frecuencia"])])])
    resultado = ""
    if prediccion[0] == 0:
        resultado = "Sano-"
    else:
        resultado = "Taquicardia-"
    return jsonify(resultado)

if __name__ == "__main__":
    app.run(host="127.0.0.1", port=8080)
