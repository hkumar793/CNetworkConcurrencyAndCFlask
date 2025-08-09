#!/bin/bash
if [ "$#" -ne 1 ]; then
    echo "Usage: $0 <number_of_threads>"
    exit 1
fi 
threads="$1"
output_file="loadtest3.data"

echo "==== Benchmarking for Duration: $threads threads ====" >>"$output_file"

for ((n = 2; n <= 20; n += 2)); do
    requests_per_second=$(ab -n 500 -c "$n" http://localhost:5000/square?num=100000 2>/dev/null | grep "Requests per second" | awk '{print $4}')


    echo "Concurrency: $n, Requests per second: $requests_per_second" >>"$output_file"
done

echo "" >>"$output_file"
 