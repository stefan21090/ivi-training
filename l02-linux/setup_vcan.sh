#!/bin/bash
# Crea e attiva vcan0, il bus CAN virtuale. Da rilanciare a ogni riavvio di WSL.

if [ "$(id -u)" -ne 0 ]; then
    echo "Errore: servono i privilegi di root (usa sudo)" >&2
    exit 1
fi

if ip link show vcan0 > /dev/null 2>&1; then
    echo "vcan0 gia presente"
    exit 0
fi

if modprobe vcan && ip link add dev vcan0 type vcan && ip link set up vcan0; then
    echo "vcan0 creata"
else
    echo "Errore: creazione di vcan0 non riuscita" >&2
    exit 2
fi
