import serial
import matplotlib.pyplot as plt
import time
import numpy as np

# Serial port setup
SERIAL_PORT = 'COM5'
BAUD_RATE = 115200

# Create a serial connection
ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)

# Initialize plot
plt.ioff()  # Turn on interactive mode
fig, ax = plt.subplots()
line, = ax.plot([], [], 'b-', label='Mag (M)', markersize=3)
ax.set_xlabel('Sample Index (N)')
ax.set_ylabel('Magnitude (Mag)')
ax.set_title('Magnitude Plot')
plt.show(block=False)  # Show the window but don't block

# Initialize data
samples = []
magnitudes = []
transmission_times = []
start_time = time.time()
last_received_time = start_time
sample_count = 0

# Function to update plot
def update_plot():
    ax.clear()  # Clear the previous plot
    ax.plot(range(len(samples)), magnitudes, 'b-', label='Mag (M)', markersize=3)
    ax.set_xlabel('Sample Index (N)')
    ax.set_ylabel('Magnitude (Mag)')
    ax.set_title('Magnitude Plot')
    ax.set_xlim(0, len(samples))
    ax.set_ylim(0, max(magnitudes) * 1.1 if magnitudes else 1)
    ax.axhline(y=4750, linewidth=0.75, linestyle='--', color='orange', label="Step Peak Threshold")  # y=2 is just an example
    ax.axhline(y=3600, linewidth=0.75, linestyle='--', color='purple', label = "Step Trough Threshold")  # y=2 is just an example
    ax.legend()
    plt.draw()
    plt.pause(0.001)

print("Recording data...")
print("Waiting for first packet (5 second timeout)...")

#exports graphed data and raw data t to a png file.
def save_plot():
    filename = str(input("Enter the filename to save the plot (without extension): "))
    if filename.strip() != "":
        # add the saving of the list of magnitudes to a file
        with open(f'Test/{filename}.txt', 'w') as f:
            for mag in magnitudes:
                f.write(f"{mag}\n")

        # Save the plot as a PNG file
        fig.savefig(f'Test/{filename}.png', dpi=1000)
        print("saved")

def stats(values):
    try:
        start = int(input("Enter the start index: "))
        end = int(input("Enter the end index: "))
        mean_value = np.mean(values[start:end])
        variance_value = np.std(values[start:end])
        max_val = np.max(values[start:end])
        min_val = np.min(values[start:end])
        print(f"Max value between indices: {max_val:.2f}, Min value: {min_val:.2f}")
        print(f"Mean magnitude between indices: {mean_value:.2f}, Variance: {variance_value:.2f}")
    except:
        pass

def edge_timing_stats(values, upper_threshold=4900, lower_threshold=3300, sample_rate_hz=200):
    sample_period_sec = 1 / sample_rate_hz
    rising_found = False
    rising_index = None
    times_between_edges = []

    for i in range(1, len(values)):
        prev = values[i - 1]
        curr = values[i]

        if not rising_found and curr >= upper_threshold and prev < upper_threshold:
            rising_index = i
            rising_found = True

        elif rising_found and curr <= lower_threshold and prev > lower_threshold:
            falling_index = i
            time_diff = (falling_index - rising_index) * sample_period_sec
            times_between_edges.append(time_diff)
            rising_found = False  # Reset

    if times_between_edges:
        min_time = min(times_between_edges)
        max_time = max(times_between_edges)
        avg_time = sum(times_between_edges) / len(times_between_edges)

        print("\n--- Rising-Falling Edge Timing Stats ---")
        print(f"Total valid pairs: {len(times_between_edges)}")
        print(f"Min time between edges: {min_time:.3f} s")
        print(f"Max time between edges: {max_time:.3f} s")
        print(f"Average time between edges: {avg_time:.3f} s")
    else:
        print("\nNo valid rising-falling edge pairs detected.")

# Main loop to read serial data
first_packet = True
while True:
    try:
        # Read serial data
        serial_data = ser.readline().decode('utf-8').strip()

        if serial_data:
            if 'M:' in serial_data:
                try:
                    mag = int(serial_data.split('M:')[1].strip())
                    samples.append(len(samples) + 1)
                    magnitudes.append(mag)
                    transmission_times.append(time.time())
                    sample_count += 1
                    last_received_time = time.time()
                    first_packet = False
                    
                    # Print every 10th sample
                    if sample_count % 10 == 0:
                        print(f"Sample {len(samples)} - Magnitude: {mag}")
                        
                except ValueError:
                    pass

        # Check for timeout and plot    
        current_time = time.time()
        timeout = 5 if first_packet else 1
        if current_time - last_received_time > timeout:
            print(f"\nNo data received for {timeout} second{'s' if timeout > 1 else ''}...")
            
            # Calculate average frequency
            if len(transmission_times) > 1:
                total_time = transmission_times[-1] - transmission_times[0]
                avg_frequency = len(transmission_times) / total_time
                print(f"\nRecording finished:")
                print(f"Total samples: {len(samples)}")
                print(f"Average sampling frequency: {avg_frequency:.2f} Hz")
            
            # Final plot update
            edge_timing_stats(magnitudes)
            update_plot()
            break

    except Exception as e:
        print(f"Error: {e}")
        break




# Clean up
ser.close()
plt.show(block=True)  # Keep the plot window open

# Add this call at the end after stats and before save_plot()
stats(magnitudes)

save_plot()