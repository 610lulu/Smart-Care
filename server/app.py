from flask import Flask, request, jsonify, render_template
from datetime import datetime

app = Flask(__name__)
records = []

@app.route('/')
def index():
    return render_template('index.html', records=records)

@app.route('/record', methods=['POST'])
def record():
    data = request.get_json()
    item = {
        'time': datetime.now().strftime('%Y-%m-%d %H:%M:%S'),
        'type': data.get('type'),
        'content': data.get('content')
    }
    records.append(item)
    print(item)
    return jsonify({'status': 'ok'})

@app.route('/records')
def get_records():
    return jsonify(records)

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)
