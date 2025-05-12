import serial
import matplotlib.pyplot as plt
import time
import numpy as np

# Serial port setup
SERIAL_PORT = 'COM44'  # Update this based on your system
BAUD_RATE = 115200  # Make sure this matches the STM32's baud rate

# Create a serial connection
ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)

# Initialize plot
plt.ion()  # Turn on interactive mode
fig, ax = plt.subplots()
line, = ax.plot([], [], 'b-', label='Mag (M)', markersize=3)  # line object for plotting
ax.set_xlabel('Sample Index (N)')
ax.set_ylabel('Magnitude (Mag)')
ax.set_title('Real-time Mag Plot')

# Initialize data
samples = []
magnitudes = []
start_time = time.time()
last_received_time = start_time

# Paused flag (initially False)
paused = False

# Function to update plot
def update_plot():
    if magnitudes:
        ax.set_xlim(0, len(samples))  # Update x-axis range based on sample count
        ax.set_ylim(0, max(magnitudes) * 1.1 if magnitudes else 1)  # Scale y-axis to the max mag value + 10%
        line.set_data(range(len(samples)), magnitudes)  # Update line data
        fig.canvas.draw()  # Redraw the plot

# Callback function to handle spacebar press and toggle pause state
def on_key(event):
    global paused
    if event.key == ' ':
        paused = not paused
        print(f"Plot {'paused' if paused else 'resumed'}")

# Connect the spacebar key press event
fig.canvas.mpl_connect('key_press_event', on_key)

# Main loop to read serial data
while True:
    try:
        # Read serial data and store it in a different variable (e.g., serial_data)
        serial_data = ser.readline().decode('utf-8').strip()

        if serial_data:
            # Look for the expected pattern and extract the 'M' value (magnitude)
            if 'M:' in serial_data:
                try:
                    # Extract the last part after 'M:' and parse as uint32
                    mag = int(serial_data.split('M:')[1].strip())

                    # Append to data
                    samples.append(len(samples) + 1)  # Sample index
                    magnitudes.append(mag)  # Magnitude value

                    # Print for debugging
                    print(f"Sample {len(samples)} - Magnitude: {mag}")

                    # Reset the timer since we received data
                    last_received_time = time.time()

                except ValueError:
                    pass  # Handle case where data is not properly formatted

        # Check if there is a timeout (1 second of no data)
        if time.time() - last_received_time > 1:
            samples.clear()
            magnitudes.clear()
            ax.clear()
            ax.set_xlabel('Sample Index (N)')
            ax.set_ylabel('Magnitude (Mag)')
            ax.set_title('Real-time Mag Plot')

        # Only update the plot if not paused
        if not paused and len(magnitudes) > 0:
            update_plot()

        # Allow the GUI to process events without a long pause
        fig.canvas.flush_events()

    except Exception as e:
        print(f"Error: {e}")
        break

# Keep the plot open at the end
plt.show()
"X: %6d, Z: %6d, Y: %6d, M: %10lu\r\n"