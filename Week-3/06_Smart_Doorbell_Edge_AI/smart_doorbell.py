"""
Week 3 Mini Project (Edge AI & Computer Vision)
Smart Doorbell System - Raspberry Pi + Camera

- Detects faces using OpenCV (Haar Cascade)
- Classifies known vs unknown visitors using a trained LBPH model
  (TinyML-style edge model; train with train_faces.py)
- Saves a snapshot of every visitor
- Sends a notification (Telegram / webhook) with the snapshot
- Logs all events to events.csv for the dashboard

Run on Raspberry Pi:
  pip install -r requirements.txt
  python train_faces.py      # first, to learn known faces
  python smart_doorbell.py
On a laptop without a Pi camera it uses the default webcam (index 0).
"""
import csv
import os
import time
from datetime import datetime

import cv2
import requests

HERE = os.path.dirname(os.path.abspath(__file__))
SNAPSHOT_DIR = os.path.join(HERE, "snapshots")
LOG_FILE = os.path.join(HERE, "events.csv")
MODEL_FILE = os.path.join(HERE, "face_model.yml")
LABELS_FILE = os.path.join(HERE, "labels.txt")

# Optional notifications - fill to enable, leave empty to disable
TELEGRAM_BOT_TOKEN = ""   # e.g. "123456:ABC..."
TELEGRAM_CHAT_ID = ""
WEBHOOK_URL = ""          # e.g. IFTTT / Make webhook for email alerts

CONFIDENCE_LIMIT = 70     # LBPH distance below this = known visitor
COOLDOWN_SECONDS = 20     # avoid repeated alerts for the same visitor


def load_model():
    if not (os.path.exists(MODEL_FILE) and os.path.exists(LABELS_FILE)):
        print("No trained model found - every visitor will be UNKNOWN.")
        print("Run train_faces.py to teach the doorbell known faces.")
        return None, {}
    recognizer = cv2.face.LBPHFaceRecognizer_create()
    recognizer.read(MODEL_FILE)
    labels = {}
    for line in open(LABELS_FILE):
        idx, name = line.strip().split(",", 1)
        labels[int(idx)] = name
    return recognizer, labels


def notify(message, snapshot_path):
    print("NOTIFICATION:", message)
    if TELEGRAM_BOT_TOKEN and TELEGRAM_CHAT_ID:
        try:
            with open(snapshot_path, "rb") as photo:
                requests.post(
                    f"https://api.telegram.org/bot{TELEGRAM_BOT_TOKEN}/sendPhoto",
                    data={"chat_id": TELEGRAM_CHAT_ID, "caption": message},
                    files={"photo": photo}, timeout=15)
        except Exception as e:
            print("Telegram notification failed:", e)
    if WEBHOOK_URL:
        try:
            requests.post(WEBHOOK_URL, json={"message": message}, timeout=15)
        except Exception as e:
            print("Webhook notification failed:", e)


def log_event(visitor, status, snapshot):
    new_file = not os.path.exists(LOG_FILE)
    with open(LOG_FILE, "a", newline="") as f:
        writer = csv.writer(f)
        if new_file:
            writer.writerow(["timestamp", "visitor", "status", "snapshot"])
        writer.writerow([datetime.now().isoformat(timespec="seconds"),
                         visitor, status, snapshot])


def main():
    os.makedirs(SNAPSHOT_DIR, exist_ok=True)
    face_cascade = cv2.CascadeClassifier(
        cv2.data.haarcascades + "haarcascade_frontalface_default.xml")
    recognizer, labels = load_model()
    camera = cv2.VideoCapture(0)
    if not camera.isOpened():
        print("Camera not found. Connect the Pi Camera / webcam and retry.")
        return
    print("Smart Doorbell running. Press Q to quit.")
    last_alert = 0
    while True:
        ok, frame = camera.read()
        if not ok:
            break
        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        faces = face_cascade.detectMultiScale(gray, 1.1, 5, minSize=(80, 80))
        for (x, y, w, h) in faces:
            name, status = "Unknown", "UNKNOWN"
            if recognizer is not None:
                label, confidence = recognizer.predict(gray[y:y + h, x:x + w])
                if confidence < CONFIDENCE_LIMIT:
                    name, status = labels.get(label, "Unknown"), "KNOWN"
            color = (0, 200, 0) if status == "KNOWN" else (0, 0, 255)
            cv2.rectangle(frame, (x, y), (x + w, y + h), color, 2)
            cv2.putText(frame, f"{name} ({status})", (x, y - 10),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.8, color, 2)
            if time.time() - last_alert > COOLDOWN_SECONDS:
                last_alert = time.time()
                stamp = datetime.now().strftime("%Y%m%d_%H%M%S")
                snapshot = os.path.join(SNAPSHOT_DIR, f"visitor_{stamp}.jpg")
                cv2.imwrite(snapshot, frame)
                log_event(name, status, os.path.basename(snapshot))
                notify(f"Doorbell: {name} visitor ({status}) at the door!",
                       snapshot)
        cv2.imshow("Smart Doorbell", frame)
        if cv2.waitKey(1) & 0xFF == ord("q"):
            break
    camera.release()
    cv2.destroyAllWindows()


if __name__ == "__main__":
    main()
