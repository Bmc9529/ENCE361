import serial
import matplotlib.pyplot as plt
import time
import numpy as np
from matplotlib.widgets import CheckButtons

# Serial port setup
SERIAL_PORT = 'COM5'
BAUD_RATE = 115200
ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)

# Initialize plot
plt.ioff()
fig, ax = plt.subplots()
fig.subplots_adjust(left=0.1, right=0.8)  # Make room for buttons

# Plot lines
line1, = ax.plot([], [], 'b-', label='Mag (M)', linewidth=2, zorder=2)
line2, = ax.plot([], [], 'r-', label='Ref (R)', linewidth=1, zorder=1)

ax.set_xlabel('Sample Index (N)')
ax.set_ylabel('Value')
ax.set_title('Magnitude vs Reference')
plt.show(block=False)

# Add checkboxes
rax = plt.axes([0.82, 0.4, 0.15, 0.15])
labels = ['Mag (M)', 'Ref (R)']
visibility = [True, True]
check = CheckButtons(rax, labels, visibility)

def toggle_line(label):
    if label == 'Mag (M)':
        line1.set_visible(not line1.get_visible())
    elif label == 'Ref (R)':
        line2.set_visible(not line2.get_visible())
    plt.draw()

check.on_clicked(toggle_line)

# Initialize data
samples = []
magnitudes = []
references = []
transmission_times = []
start_time = time.time()
last_received_time = start_time
sample_count = 0

# Plot update function
def update_plot():
    line1.set_data(range(len(samples)), magnitudes)
    line2.set_data(range(len(samples)), references)
    ax.relim()
    ax.autoscale_view()
    plt.draw()
    plt.pause(0.001)

print("Recording data...")
print("Waiting for first packet (5 second timeout)...")

def save_plot():
    filename = str(input("Enter the filename to save the plot (without extension): "))
    if filename.strip() != "":
        with open(f'Test/{filename}.txt', 'w') as f:
            f.write("M\tR\n")
            for m, r in zip(magnitudes, references):
                f.write(f"{m}\t{r}\n")
        fig.savefig(f'Test/{filename}.png', dpi=1000)
        print("saved")

def stats(values):
    try:
        start = int(input("Enter the start index: "))
        end = int(input("Enter the end index: "))
        mean_value = np.mean(values[start:end])
        variance_value = np.std(values[start:end])
        print(f"Mean between indices: {mean_value:.2f}, Std Dev: {variance_value:.2f}")
    except:
        pass

# Main loop
first_packet = True
while True:
    try:
        serial_data = ser.readline().decode('utf-8').strip()

        if serial_data and 'M:' in serial_data and 'R:' in serial_data:
            try:
                parts = serial_data.split('M:')[1].split('R:')
                mag = int(parts[0].strip())
                ref = int(parts[1].strip())

                samples.append(len(samples) + 1)
                magnitudes.append(mag)
                references.append(ref)
                transmission_times.append(time.time())
                sample_count += 1
                last_received_time = time.time()
                first_packet = False

                if sample_count % 100 == 0:
                    print(f"Sample {len(samples)} - M: {mag}, R: {ref}")

            except ValueError:
                pass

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

ser.close()
plt.show(block=True)
stats(magnitudes)
save_plot()

