import matplotlib.pyplot as plt

def read_timing_results(filename):
    n_vals, naive_times, mr_times = [], [], []
    s_vals, mr_s_times = [], []
    with open(filename, 'r') as f:
        lines = f.readlines()
    mode = 'n'
    for line in lines:
        line = line.strip()
        if line.startswith('n '):
            mode = 'n'
            continue
        if line.startswith('s '):
            mode = 's'
            continue
        if not line or line.startswith('#'):
            continue
        if mode == 'n':
            parts = line.split()
            if len(parts) == 3:
                n, naive, mr = map(int, parts)
                n_vals.append(n)
                naive_times.append(naive)
                mr_times.append(mr)
        elif mode == 's':
            parts = line.split()
            if len(parts) == 2:
                s, mr = map(int, parts)
                s_vals.append(s)
                mr_s_times.append(mr)
    return n_vals, naive_times, mr_times, s_vals, mr_s_times

def plot_graphs(filename):
    n_vals, naive_times, mr_times, s_vals, mr_s_times = read_timing_results(filename)
    plt.figure(figsize=(10, 5))
    plt.plot(n_vals, naive_times, label='Naive')
    plt.plot(n_vals, mr_times, label='Miller-Rabin (s=2)')
    plt.xlabel('n (bits)')
    plt.ylabel('Time (ms)')
    plt.title('Prime Generation Time vs n')
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.show()

    plt.figure(figsize=(10, 5))
    plt.plot(s_vals, mr_s_times, marker='o')
    plt.xlabel('s (Miller-Rabin parameter)')
    plt.ylabel('Time (ms)')
    plt.title('Miller-Rabin Prime Generation Time for 32 bits vs s')
    plt.grid(True)
    plt.tight_layout()
    plt.show()

if __name__ == '__main__':
    plot_graphs('timing_results.txt')
