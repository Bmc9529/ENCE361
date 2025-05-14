import matplotlib.pyplot as plt
import numpy as np

def plot_magnitude_data(filename):
    # Read magnitudes from file
    magnitudes = []
    try:
        with open(f'Data/{filename}', 'r') as file:
            for line in file:
                try:
                    mag = np.sqrt(float(line.strip()))
                    # convert 32 bit uint with range -2-2g to acceleration
                    mag = mag * (4.0 / 65536.0) * 9.81
                    magnitudes.append(mag)
                except ValueError:
                    print(f"Skipping invalid line: {line}")
    except FileNotFoundError:
        print(f"Error: File 'Data/{filename}.txt' not found")
        return

    # Create plot
    plt.figure(figsize=(10, 6))
    plt.plot(range(len(magnitudes)), magnitudes, 'b-', label='Magnitude')
    plt.xlabel('Sample Index')
    plt.ylabel('Magnitude')
    plt.title(f'Magnitude Plot - {filename}')
    plt.grid(True)
    plt.legend()
    plt.show()

if __name__ == "__main__":
    filename = "200HzFilter30BSteps12.txt"
    plot_magnitude_data(filename)