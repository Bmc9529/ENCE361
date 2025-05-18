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
            update_plot()
            break

    except Exception as e:
        print(f"Error: {e}")
        break

# Clean up
ser.close()
plt.show(block=True)  # Keep the plot window open

stats(magnitudes)

save_plot()