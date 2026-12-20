"""
Mobile notifications for smart home alerts (Telegram / webhook).
Fill the tokens below to enable. Get a Telegram bot token from @BotFather.
"""
import requests

TELEGRAM_BOT_TOKEN = ""   # e.g. "123456:ABC..."
TELEGRAM_CHAT_ID = ""
WEBHOOK_URL = ""          # IFTTT / Make webhook for email or app alerts

def send_notification(message):
    print("NOTIFICATION:", message)
    if TELEGRAM_BOT_TOKEN and TELEGRAM_CHAT_ID:
        requests.post(
            f"https://api.telegram.org/bot{TELEGRAM_BOT_TOKEN}/sendMessage",
            data={"chat_id": TELEGRAM_CHAT_ID, "text": message}, timeout=15)
    if WEBHOOK_URL:
        requests.post(WEBHOOK_URL, json={"message": message}, timeout=15)

if __name__ == "__main__":
    send_notification("Smart Home: motion detected while in away mode!")
