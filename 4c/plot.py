import matplotlib.pyplot as plt

# Data storage
data = {}

# Read the data from the results file
with open("loadtest3.data", "r") as file:
    current_threads = None
    for line in file:
        if "==== Benchmarking for Duration:" in line:
            # Extract the number of threads from the line
            current_threads = int(line.split(":")[1].strip().split()[0])
            if current_threads not in data:
                data[current_threads] = {'concurrency': [], 'requests_per_second': []}
        elif "Concurrency:" in line and current_threads is not None:
            parts = line.split(", ")
            concurrency_value = int(parts[0].split(": ")[1])
            requests_value = float(parts[1].split(": ")[1])
            
            # Store the values in the data dictionary
            data[current_threads]['concurrency'].append(concurrency_value)
            data[current_threads]['requests_per_second'].append(requests_value)

# Plotting the data
plt.figure(figsize=(10, 6))

# Plot for each thread count
for thread, values in data.items():
    plt.plot(values['concurrency'], values['requests_per_second'], marker='o', label=f'Threads: {thread}', linestyle='-')

plt.title('Load vs Throughput Plot')
plt.xlabel('Concurrent Requests')
plt.ylabel('Throughput(Requests/Sec)')
plt.xticks(range(2, 21, 2))  # Set x-ticks to match concurrency values
plt.legend()
plt.grid()
plt.tight_layout()

# Save the plot as an image file
plt.savefig('loadtest3.jpg')

# Optionally, show the plot
