import json
import threading
import time
import os
from datetime import datetime
import paho.mqtt.client as mqtt
from flask import Flask, render_template
import mysql.connector

app = Flask(__name__)

db_config = {
    'user': 'root',
    'password': '',
    'host': 'localhost',
    'database': 'sensor_db'
}

mqtt_started = False


def save_to_db(sensor_type, value):
    conn = mysql.connector.connect(**db_config)
    cursor = conn.cursor()
    timestamp = datetime.now()
    query = "INSERT INTO sensor_data (sensor_type, value, timestamp) VALUES (%s, %s, %s)"
    cursor.execute(query, (sensor_type, value, timestamp))
    conn.commit()
    cursor.close()
    conn.close()
    print(f"[DB] Data disimpan: {sensor_type}, {value}, {timestamp}")


def get_all_data():
    conn = mysql.connector.connect(**db_config)
    cursor = conn.cursor()
    cursor.execute("SELECT id, sensor_type, value, timestamp FROM sensor_data ORDER BY timestamp DESC")
    data = cursor.fetchall()
    cursor.close()
    conn.close()
    return data


def on_connect(client, userdata, flags, rc):
    print(f"[MQTT] Terhubung ke broker (RC={rc}) | Thread: {threading.get_ident()}")
    print("[MQTT] Subscribe ke topik: sensor/data")
    client.subscribe("sensor/data")


def on_message(client, userdata, msg):
    try:
        data = json.loads(msg.payload.decode())
        sensor_type = data['sensor_type']
        value = data['value']
        print(f"[MQTT] Pesan diterima: {data} | Thread: {threading.get_ident()}")
        save_to_db(sensor_type, value)
    except Exception as e:
        print(f"[ERROR] Gagal parsing pesan: {e}")


def run_mqtt():
    print(f"[THREAD] Menjalankan MQTT client... | Thread ID: {threading.get_ident()}")
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = on_message
    client.connect("localhost", 1884, 60)
    client.loop_forever()


@app.route('/')
def index():
    """Tampilkan semua data sensor di halaman web."""
    data = get_all_data()
    return render_template('index.html', data=data)


if __name__ == '__main__':
    print(f"[MAIN] Flask dijalankan | PID: {os.getpid()} | Thread utama: {threading.get_ident()}")
    if not mqtt_started:
        mqtt_started = True
        mqtt_thread = threading.Thread(target=run_mqtt)
        mqtt_thread.daemon = True
        mqtt_thread.start()
        print(f"[MAIN] MQTT thread dimulai sekali | Thread ID: {mqtt_thread.ident}")
    app.run(debug=True, use_reloader=False)