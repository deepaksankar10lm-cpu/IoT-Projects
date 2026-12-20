"""
Deploy a TensorFlow Lite model on Raspberry Pi for image classification.
1. Download/convert a .tflite model (e.g. MobileNet) as model.tflite
2. Put class names, one per line, in labels.txt
3. pip install tflite-runtime opencv-python numpy
4. python tflite_classify.py image.jpg
"""
import sys
import cv2
import numpy as np

try:
    from tflite_runtime.interpreter import Interpreter
except ImportError:
    from tensorflow.lite.python.interpreter import Interpreter

MODEL = "model.tflite"
LABELS = [line.strip() for line in open("labels.txt")] if __import__("os").path.exists("labels.txt") else []

def classify(image_path):
    interpreter = Interpreter(model_path=MODEL)
    interpreter.allocate_tensors()
    inp = interpreter.get_input_details()[0]
    out = interpreter.get_output_details()[0]
    height, width = inp["shape"][1], inp["shape"][2]
    img = cv2.imread(image_path)
    img = cv2.resize(cv2.cvtColor(img, cv2.COLOR_BGR2RGB), (width, height))
    data = np.expand_dims(img.astype(np.float32) / 255.0, axis=0)
    interpreter.set_tensor(inp["index"], data)
    interpreter.invoke()
    scores = interpreter.get_tensor(out["index"])[0]
    best = int(np.argmax(scores))
    label = LABELS[best] if best < len(LABELS) else str(best)
    print(f"Prediction: {label}  Confidence: {scores[best] * 100:.1f}%")

if __name__ == "__main__":
    classify(sys.argv[1] if len(sys.argv) > 1 else "image.jpg")
