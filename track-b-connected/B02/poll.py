import time
import requests

ESP_IP = "192.168.1.35"  # update to the IP on the serial monitor
URL = f"http://{ESP_IP}/data"

while True:
    try:
        r = requests.get(URL, timeout=5)
        r.raise_for_status()
        data = r.json()
        ms = r.elapsed.total_seconds() * 1000
        print(f"t={data['t']} C  h={data['h']} %  ({ms:.0f} ms)")
    except requests.RequestException as e:
        print("request failed:", e)
    time.sleep(5)