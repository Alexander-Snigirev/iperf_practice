#!/bin/bash

INTERFACE1="enx00e04c6803b4"
INTERFACE2="eno1"
TERMINAL_PIDS=()
CLEANUP_DONE=false

create_terminal() {
	local position=$1
	local title=$2
	local command=$3

	case $position in
		"top-left")
			geometry="--geometry=60x20+50+50"
			;;
		"top-right")
			geometry="--geometry=60x20+720+50"
			;;
		"bottom-left")
			geometry="--geometry=60x20+50+450"
			;;
		"bottom-right")
			geometry="--geometry=60x20+720+450"
			;;
	esac

	gnome-terminal --title="$title" $geometry -- bash -c "$command; exec bash" &
	local term_pid=$!
	TERMINAL_PIDS+=($term_pid)
}

close_all_terminals() {
	echo "Closing terminals..."

	sudo pkill -f "./iperf3" 2>/dev/null

	sleep 1

	for pid in "${TERMINAL_PIDS[@]}"; do
		if ps -p "$pid" > /dev/null 2>&1; then
			kill -TERM "$pid" 2>/dev/null
		fi
	done

	sleep 1

	for pid in "${TERMINAL_PIDS[@]}"; do
		if ps -p "$pid" > /dev/null 2>&1; then
			kill -KILL "$pid" 2>/dev/null
		fi
	done

	pkill -f "Server-eth" 2>/dev/null
	pkill -f "Client-eth" 2>/dev/null

	TERMINAL_PIDS=()
}

main() {
	echo "=== ./Iperf3 test initialization ==="

	echo "Interface checking..."
	if ! ip link show "$INTERFACE1" &>/dev/null; then
		echo "ERROR: Interface $INTERFACE1 do not exist"
		echo "Existing interfaces:"
		ip link show | grep -E '^[0:9]+:' | cut -d: -f2
		exit 1
	fi

	if ! ip link show "$INTERFACE2" &>/dev/null; then
		echo "ERROR: Interface $INTERFACE2 do not exist"
		echo "Existing interfaces:"
		ip link show | grep -E '^[0:9]+:' | cut -d: -f2
		exit 1
	fi

	echo "Interfaces $INTERFACE1 and $INTERFACE2 has been found"
	# sudo ufw allow 5201/udp
	sudo ip netns del netns_eth0 2>/dev/null || true
	sudo ip netns del netns_eth1 2>/dev/null || true
	
	sudo ip link set $INTERFACE1 mtu 9000
	sudo ip link set $INTERFACE2 mtu 9000
	sudo ip link set $INTERFACE1 up
	sudo ip link set $INTERFACE2 up

	echo "Network namespaces creation..."
	sudo ip netns add netns_eth0
	sudo ip netns add netns_eth1
	sudo ip link set $INTERFACE1 netns netns_eth0
	sudo ip link set $INTERFACE2 netns netns_eth1
	sudo ip netns exec netns_eth0 ip addr add 192.168.0.1/24 dev $INTERFACE1
	sudo ip netns exec netns_eth1 ip addr add 192.168.0.2/24 dev $INTERFACE2
	sudo ip netns exec netns_eth0 ip link set $INTERFACE1 up
	sudo ip netns exec netns_eth1 ip link set $INTERFACE2 up

	echo "Configuration is complete"
	sleep 2

	echo "./Iperf3 loading..."

	create_terminal "top-left" "Server-eth1" \
		"sudo ip netns exec netns_eth1 taskset -c 0 ./iperf3 -s -B 192.168.0.2" 

	sleep 1	

	# create_terminal "top-right" "Server-eth0" \
	# 	"sudo ip netns exec netns_eth0 taskset -c 1 ./iperf3 -s -B 192.168.0.1"

	sleep 3

	# create_terminal "bottom-left" "Client-eth0->eth1" \
	# 	"sudo ip netns exec netns_eth0 taskset -c 0-3 ./iperf3 -c 192.168.0.2 -P 4 -b 0 -t 0 -u --gap '1/2/40:90|50:10' -Y '2/1200:95|200:5'"

	# create_terminal "bottom-right" "Client-eth1->eth0" \
	# 	"sudo ip netns exec netns_eth1 taskset -c 0-3 ./iperf3 -c 192.168.0.1 -P 4 -b 0 -t 0 -u --gap '2/4u/1u' -l 700 -Q 1300"




	create_terminal "bottom-left" "Client-eth0->eth1" \
		"sudo ip netns exec netns_eth0 taskset -c 0-3 ./iperf3 -c 192.168.0.2 -P 4 -b 0 -t 10 -u --gap '2/50/20'"

	create_terminal "bottom-left" "Server Wireshark" \
		"sudo ip netns exec netns_eth1 wireshark"

	echo "Complete"

	echo "Press Ctrl+C to finish test"
	while true; do
		sleep 10
	done
}

cleanup() {
	if [ "$CLEANUP_DONE" = true ]; then
		return
	fi
	CLEANUP_DONE=true

	echo ""
	echo "=== Finishing test ==="

	close_all_terminals

	echo "Network namespaces cleaning..."
	sudo ip netns del netns_eth0 2>/dev/null || true
	sudo ip netns del netns_eth1 2>/dev/null || true

	echo "Interfaces recovery..."
	sudo ip netns exec netns_eth0 ip link set $INTERFACE1 netns 1 2>/dev/null || true
	sudo ip netns exec netns_eth1 ip link set $INTERFACE2 netns 1 2>/dev/null || true

	sleep 1
	echo "Cleaning is complete"
	exit 0
}

trap cleanup EXIT INT TERM

main "$@"
