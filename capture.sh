#!/bin/bash
set -e

PCAP_FILE="/tmp/all_traffic.pcap"

if [ -f "$PCAP_FILE" ]; then
  echo "Removing old capture: $PCAP_FILE"
  rm -f "$PCAP_FILE"
fi

echo "Starting packet capture..."
tcpdump -i any tcp -w "$PCAP_FILE" >/dev/null 2>&1 &
TCPDUMP_PID=$!

sleep 2

# Check if tcpdump is still running
if ! kill -0 $TCPDUMP_PID 2>/dev/null; then
    echo "Warning: tcpdump failed to start"
    echo "Continuing without packet capture..."
    TCPDUMP_PID=""
fi

echo "Running Python script"
echo "================================================"

python main.py

echo "================================================"
echo "Python script finished. Allowing final packets to arrive..."

sleep 1

echo "Stopping packet capture..."

if [ -n "$TCPDUMP_PID" ] && kill -0 $TCPDUMP_PID 2>/dev/null; then
    kill $TCPDUMP_PID
    wait $TCPDUMP_PID 2>/dev/null || true
    echo "Packet capture stopped."
else
    echo "No packet capture to stop."
fi

echo "Capture complete: $PCAP_FILE"
echo
echo "Analyzing captured packets..."

SELF_IP=$(hostname -I | awk '{print $1}')

SENT_BYTES=$(tcpdump -r /tmp/all_traffic.pcap -nn -q "src $SELF_IP and tcp" 2>/dev/null \
  | awk '{print $NF}' | grep -Eo "[0-9]+$" \
  | awk '{s+=$1} END {print s+0}')

RECV_BYTES=$(tcpdump -r /tmp/all_traffic.pcap -nn -q "dst $SELF_IP and tcp" 2>/dev/null \
  | awk '{print $NF}' | grep -Eo "[0-9]+$" \
  | awk '{s+=$1} END {print s+0}')

TOTAL_BYTES=$((SENT_BYTES + RECV_BYTES))

format_bytes() {
  local bytes=$1
  if (( bytes >= 1048576 )); then
    printf "%.2f MB" "$(echo "$bytes / 1048576" | bc -l)"
  elif (( bytes >= 1024 )); then
    printf "%.2f kB" "$(echo "$bytes / 1024" | bc -l)"
  else
    printf "%d B" "$bytes"
  fi
}

echo "Sent:     $(format_bytes "$SENT_BYTES")"
echo "Received: $(format_bytes "$RECV_BYTES")"
echo "Total:    $(format_bytes "$TOTAL_BYTES")"
