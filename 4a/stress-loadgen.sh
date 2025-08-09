#!/bin/bash

if [ "$#" -ne 3 ]; then
    echo "Usage: $0 <number_of_clients> <server_ip> <server_port>"
    exit 1
fi

NUM_CLIENTS=$1
SERVER_IP=$2
SERVER_PORT=$3
gcc stress-client.c -o client

if [ $? -ne 0 ]; then
    echo "Compilation of client.c failed"
    exit 1
fi

# echo "Starting $NUM_CLIENTS clients to connect to $SERVER_IP:$SERVER_PORT"

latency=0
data_transfer=0

start_time=$(date +%s.%N)
for ((i = 1; i <= NUM_CLIENTS; i++)); do     
    ./client "$SERVER_IP" "$SERVER_PORT" > /dev/null 2>&1 &

done
wait

end_time=$(date +%s.%N)
data_transfer=$((10 * $NUM_CLIENTS))
latency=$(echo "$end_time - $start_time" | bc)

average_latency=$(echo "($latency * 1000) / $NUM_CLIENTS" | bc -l)
throughput=$(echo "scale=2; ($data_transfer/1024) / $latency" | bc) 

 echo -e "Completed $client clients in average latency is $average_latency milli sec and throughput is $throughput KB/sec.\n"
