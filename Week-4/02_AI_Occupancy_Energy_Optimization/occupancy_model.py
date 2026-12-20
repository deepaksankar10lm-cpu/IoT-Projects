"""
Week 4: AI Occupancy Prediction & Energy Optimization
Trains a Random Forest model to predict room occupancy from sensor data
(temperature, humidity, light, sound, hour), then uses the prediction to
automate lights/fans and estimate energy saved vs always-on.

Run: pip install -r requirements.txt && python occupancy_model.py
Demonstration data is simulated; replace with logged ESP32 data
(sensor_log.csv with the same columns) for real deployment.
"""
import os
import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from sklearn.ensemble import RandomForestClassifier
from sklearn.model_selection import train_test_split
from sklearn.metrics import accuracy_score, classification_report

HERE = os.path.dirname(os.path.abspath(__file__))
rng = np.random.default_rng(7)

# ---- 2 weeks of hourly demonstration sensor data ----
hours = 24 * 14
hour_of_day = np.arange(hours) % 24
occupied = ((hour_of_day >= 7) & (hour_of_day <= 9)) | \
           ((hour_of_day >= 17) & (hour_of_day <= 23))
occupied = occupied & (rng.random(hours) > 0.12)          # occasional absence
temperature = 27 + occupied * 2.5 + rng.normal(0, 1.0, hours)
humidity = 58 + occupied * 6 + rng.normal(0, 3, hours)
light = np.where((hour_of_day >= 7) & (hour_of_day <= 18),
                 rng.normal(2200, 350, hours), rng.normal(250, 90, hours))
light = light + occupied * 500                            # lamps on when home
sound = np.where(occupied, rng.normal(1800, 350, hours),
                 rng.normal(500, 120, hours))
df = pd.DataFrame({
    "hour": hour_of_day, "temperature": temperature.round(1),
    "humidity": humidity.round(1), "light": light.astype(int),
    "sound": sound.astype(int), "occupied": occupied.astype(int),
})
df.to_csv(os.path.join(HERE, "sensor_log.csv"), index=False)

# ---- Train occupancy prediction model ----
X = df[["hour", "temperature", "humidity", "light", "sound"]]
y = df["occupied"]
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.25, random_state=42)
model = RandomForestClassifier(n_estimators=150, random_state=42)
model.fit(X_train, y_train)
pred = model.predict(X_test)
print(f"Occupancy prediction accuracy: {accuracy_score(y_test, pred) * 100:.1f}%")
print(classification_report(y_test, pred, target_names=["Vacant", "Occupied"]))
print("Feature importance:")
for name, score in sorted(zip(X.columns, model.feature_importances_),
                          key=lambda x: -x[1]):
    print(f"  {name}: {score:.3f}")

# ---- Energy optimization simulation (one day) ----
day = df.iloc[-24:].copy()
day["predicted_occupied"] = model.predict(day[X.columns])
day["light_on"] = (day["predicted_occupied"] == 1) & (day["light"] < 1500)
day["fan_on"] = (day["predicted_occupied"] == 1) & (day["temperature"] >= 29)
smart_wh = day["light_on"].sum() * 9 + day["fan_on"].sum() * 55
always_wh = 24 * 9 + 24 * 55
print(f"\nSmart automation energy (1 day): {smart_wh:.0f} Wh")
print(f"Always-on energy (1 day):        {always_wh:.0f} Wh")
print(f"Energy saved: {(1 - smart_wh / always_wh) * 100:.1f}%")

fig, ax = plt.subplots(figsize=(11, 4.5))
ax.plot(day["hour"], day["occupied"], "o-", label="Actual occupancy")
ax.plot(day["hour"], day["predicted_occupied"], "x--", label="Predicted occupancy")
ax.set_xlabel("Hour of day"); ax.set_ylabel("Occupied (1 = yes)")
ax.set_title("Occupancy Prediction vs Actual (last day)")
ax.legend(); ax.grid(alpha=0.3)
fig.tight_layout()
fig.savefig(os.path.join(HERE, "occupancy_prediction.png"), dpi=150)
day.to_csv(os.path.join(HERE, "energy_simulation.csv"), index=False)
print("Saved occupancy_prediction.png and energy_simulation.csv")
