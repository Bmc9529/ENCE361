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
plt.ion()  # Turn on interactive mode
fig, ax = plt.subplots()
line_x, = ax.plot([], [], 'r-', label='X', markersize=3)
line_y, = ax.plot([], [], 'g-', label='Y', markersize=3)
line_z, = ax.plot([], [], 'b-', label='Z', markersize=3)
ax.set_xlabel('Sample Index (N)')
ax.set_ylabel('Acceleration')
ax.set_title('XYZ Acceleration Plot')
plt.show(block=False)

# Initialize data
samples = []
x_values = []
y_values = []
z_values = []
transmission_times = []
start_time = time.time()
last_received_time = start_time
sample_count = 0

def stats():
    try:
        start = int(input("Enter the start index: "))
        end = int(input("Enter the end index: "))
        print(f"X mean: {np.mean(x_values[start:end]):.2f}, Variance: {np.std(x_values[start:end]):.2f}")
        print(f"Y mean: {np.mean(y_values[start:end]):.2f}, Variance: {np.std(y_values[start:end]):.2f}")
        print(f"Z mean: {np.mean(z_values[start:end]):.2f}, Variance: {np.std(z_values[start:end]):.2f}")
    except:
        pass

# Function to update plot
def update_plot():
    ax.clear()
    ax.plot(range(len(samples)), x_values, 'r-', label='X', markersize=3)
    ax.plot(range(len(samples)), y_values, 'g-', label='Y', markersize=3)
    ax.plot(range(len(samples)), z_values, 'b-', label='Z', markersize=3)
    ax.set_xlabel('Sample Index (N)')
    ax.set_ylabel('Acceleration')
    ax.set_title('XYZ Acceleration Plot')
    ax.set_xlim(0, len(samples))
    ax.set_ylim(min(min(x_values or [0]), min(y_values or [0]), min(z_values or [0])) * 1.1,
                max(max(x_values or [1]), max(y_values or [1]), max(z_values or [1])) * 1.1)
    ax.legend()
    plt.draw()
    plt.pause(0.001)

def save_plot():
    filename = str(input("Enter the filename to save the plot (without extension): "))
    if filename.strip() != "":
        # Save the raw data
        with open(f'Data/{filename}.txt', 'w') as f:
            for x, y, z in zip(x_values, y_values, z_values):
                f.write(f"{x},{y},{z}\n")
        
        # Save the plot
        fig.savefig(f'Data/{filename}.png', dpi=1000)
        print("saved")

print("Recording data...")
print("Waiting for first packet (5 second timeout)...")

# Main loop to read serial data
first_packet = True
while True:
    try:
        # Read serial data
        serial_data = ser.readline().decode('utf-8').strip()

        if serial_data:
            try:
                # Parse X, Y, Z values from string format "X: %5d, Y: %5d, Z: %5d"
                parts = serial_data.split(',')
                x = int(parts[0].split(':')[1])
                y = int(parts[1].split(':')[1])
                z = int(parts[2].split(':')[1])
                
                samples.append(len(samples) + 1)
                x_values.append(x)
                y_values.append(y)
                z_values.append(z)
                transmission_times.append(time.time())
                sample_count += 1
                last_received_time = time.time()
                first_packet = False
                
                # Print every 10th sample
                if sample_count % 100 == 0:
                    print(f"Sample {len(samples)} - X: {x}, Y: {y}, Z: {z}")
                    
            except (ValueError, IndexError):
                print(f"Invalid data format: {serial_data}")

        # Check for timeout
        current_time = time.time()
        timeout = 5 if first_packet else 1
        if current_time - last_received_time > timeout:
            print(f"\nNo data received for {timeout} second{'s' if timeout > 1 else ''}...")
            
            if len(transmission_times) > 1:
                total_time = transmission_times[-1] - transmission_times[0]
                avg_frequency = len(transmission_times) / total_time
                print(f"\nRecording finished:")
                print(f"Total samples: {len(samples)}")
                print(f"Average sampling frequency: {avg_frequency:.2f} Hz")
            
            update_plot()
            break

    except Exception as e:
        print(f"Error: {e}")
        break

# Clean up
ser.close()
plt.show(block=True)
stats()
save_plot()