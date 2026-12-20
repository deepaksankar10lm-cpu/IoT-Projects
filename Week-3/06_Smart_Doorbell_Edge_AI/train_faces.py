"""
Train the known-visitor model.
1. Put photos in dataset/<PersonName>/*.jpg  (10-20 clear face photos each)
2. Run: python train_faces.py
Creates face_model.yml and labels.txt used by smart_doorbell.py.
"""
import os
import cv2
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
DATASET = os.path.join(HERE, "dataset")
cascade = cv2.CascadeClassifier(
    cv2.data.haarcascades + "haarcascade_frontalface_default.xml")

faces, ids, labels = [], [], {}
for person in sorted(os.listdir(DATASET)) if os.path.isdir(DATASET) else []:
    person_dir = os.path.join(DATASET, person)
    if not os.path.isdir(person_dir):
        continue
    label_id = len(labels)
    labels[label_id] = person
    for photo in os.listdir(person_dir):
        img = cv2.imread(os.path.join(person_dir, photo), cv2.IMREAD_GRAYSCALE)
        if img is None:
            continue
        for (x, y, w, h) in cascade.detectMultiScale(img, 1.1, 5):
            faces.append(img[y:y + h, x:x + w])
            ids.append(label_id)

if not faces:
    print("No faces found. Add photos under dataset/<PersonName>/ and retry.")
else:
    recognizer = cv2.face.LBPHFaceRecognizer_create()
    recognizer.train(faces, np.array(ids))
    recognizer.save(os.path.join(HERE, "face_model.yml"))
    with open(os.path.join(HERE, "labels.txt"), "w") as f:
        for idx, name in labels.items():
            f.write(f"{idx},{name}\n")
    print(f"Trained on {len(faces)} face images for: {list(labels.values())}")
