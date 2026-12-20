/*
  Deploy an AI model on ESP32 using TensorFlow Lite Micro (occupancy).
  Steps:
    1. Train a small model (e.g. in Edge Impulse / TensorFlow) on
       [temperature, humidity, light, sound] -> occupied (0/1).
    2. Convert: xxd -i model.tflite > model.h
    3. Install the "TensorFlowLite_ESP32" library in Arduino IDE.
    4. This sketch runs inference on-device (edge AI, no cloud needed).
*/
#include <TensorFlowLite_ESP32.h>
#include "tensorflow/lite/micro/all_ops_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "model.h"  // generated from your trained .tflite model

const int kTensorArenaSize = 8 * 1024;
uint8_t tensor_arena[kTensorArenaSize];
tflite::MicroInterpreter* interpreter = nullptr;

void setup() {
  Serial.begin(115200);
  const tflite::Model* model = tflite::GetModel(model_tflite);
  static tflite::AllOpsResolver resolver;
  static tflite::MicroInterpreter static_interpreter(
      model, resolver, tensor_arena, kTensorArenaSize);
  interpreter = &static_interpreter;
  interpreter->AllocateTensors();
  Serial.println("TFLite Micro occupancy model ready");
}

void loop() {
  // Replace with live sensor readings (normalized 0-1)
  float temperature = 0.62, humidity = 0.64, light = 0.30, sound = 0.55;
  TfLiteTensor* input = interpreter->input(0);
  input->data.f[0] = temperature;
  input->data.f[1] = humidity;
  input->data.f[2] = light;
  input->data.f[3] = sound;
  interpreter->Invoke();
  float occupancy = interpreter->output(0)->data.f[0];
  Serial.print("Occupancy probability: ");
  Serial.println(occupancy);
  Serial.println(occupancy > 0.5 ? "Occupied - automation ON"
                                 : "Vacant - energy saving mode");
  delay(5000);
}
