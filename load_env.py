"""Reads pin numbers from .env and passes them to the firmware as PIN_* defines."""
import os
import sys

Import("env", "projenv")

KEYS = ("ENA", "IN1", "IN2", "ENB", "IN3", "IN4", "STEER_PIN")
path = os.path.join(env.subst("$PROJECT_DIR"), ".env")

if not os.path.isfile(path):
    sys.exit("Error: .env not found. Copy .env.example to .env and set your pins.")

values = {}
with open(path, encoding="utf-8") as f:
    for line in f:
        line = line.split("#", 1)[0].strip()
        if "=" in line:
            key, value = line.split("=", 1)
            values[key.strip()] = value.strip()

bad = [k for k in KEYS if not (values.get(k, "").isascii() and values.get(k, "").isdigit())]
if bad:
    sys.exit("Error: .env needs a GPIO number for: " + ", ".join(bad))

# int() drops leading zeros, which C++ would read as octal
projenv.Append(CPPDEFINES=[("PIN_" + k, int(values[k])) for k in KEYS])
