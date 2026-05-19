#!/bin/bash

echo "=========================================="
echo "   SYSTEM CALL ANOMALY MONITOR DASHBOARD"
echo "=========================================="

sleep 2

while true
do
    clear

    echo "=========================================="
    echo "   SYSTEM CALL ANOMALY MONITOR DASHBOARD"
    echo "=========================================="

    echo ""
    echo "Live Kernel Monitoring"
    echo "Timestamp: $(date)"
    echo ""

    cat /proc/anomaly_monitor

    echo ""
    echo "=========================================="
    echo "Press CTRL+C to stop monitoring"
    echo "=========================================="

    sleep 1
done
