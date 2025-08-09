<!-- Extra Files -->
1. loadgen.sh: Use this to generate the data for particular thread pool
   Usage     : ./loadgen.sh <thread pool size>

2. plot.py: to plot the graph for particular url requests

<!-- For generating loadtest1 data -->
1. for threads in (15 , 17 , 20)
    start the server
    <!-- used loadgen.sh -->
    extract requests_per_second from this command"ab -n 500 -c "$n" http://localhost:5000/cube?num=9991" where n is concurrent_requests from 2 to 20 with step size of 2.
    store requests_per_second and n in loadtest1.data
    stop the server

2. use plot.py to plot the data in point no. 1


<!-- For generating loadtest2 data -->
1. for threads in (15 , 17 , 20)
    start the server
    <!-- used loadgen.sh -->
    extract requests_per_second from this command"ab -n 500 -c "$n" http://localhost:5000/square?num=100000" where n is concurrent_requests from 2 to 20 with step size of 2.
    store requests_per_second and n in loadtest2.data
    stop the server

2. use plot.py to plot the data in point no. 1


<!-- For generating loadtest3 data -->
1. for threads in (15 , 17 , 20)
    start the server
    <!-- used loadgen.sh -->
    extract requests_per_second from this command"ab -n 500 -c "$n" http://localhost:5000/prime?num=100000" where n is concurrent_requests from 2 to 20 with step size of 2.
    store requests_per_second and n in loadtest3.data
    stop the server

2. use plot.py to plot the data in point no. 1