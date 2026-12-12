#!/bin/bash
# Genera las librerías MAVLink de GRIFO a partir de grifo.xml.
#   Requisitos:  pip install pymavlink   y la carpeta message_definitions/v1.0 de MAVLink
#                (common.xml, standard.xml, minimal.xml) junto a grifo.xml o en DEFS.
#   Salida:      c/      → librería C (solo .h) para la Zynq y para GRIFO (Qt)
#                python/ → módulo Python (para el emulador del vehículo y pruebas)
set -e
cd "$(dirname "$0")"
DEFS=${DEFS:-.}
for f in common.xml standard.xml minimal.xml; do
    [ -f "$f" ] || cp "$DEFS/$f" . 2>/dev/null || { echo "Falta $f (descárgalo de github.com/mavlink/mavlink, carpeta message_definitions/v1.0)"; exit 1; }
done
rm -rf c python
mavgen.py --lang=C --wire-protocol=2.0 --output=c grifo.xml
mkdir -p python
mavgen.py --lang=Python3 --wire-protocol=2.0 --output=python/grifo.py grifo.xml
echo "Listo: c/grifo/grifo.h (incluye common) y python/grifo.py"
