#!/bin/sh
set -e
cd "$(dirname "$0")"
cc -std=c11 -Wall -Wextra -O2 main.c bus.c reservation.c utilities.c file_handler.c reports.c dashboard.c -o red_force_bus
./red_force_bus
