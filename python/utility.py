import time

def stopwatch(func, label: str, *args):
    start_time = time.perf_counter()
    output = func(*args)
    end_time = time.perf_counter()

    elapsed_time = end_time - start_time
    print(f"{label} Execution time: {elapsed_time:.4f} seconds")

    return output
