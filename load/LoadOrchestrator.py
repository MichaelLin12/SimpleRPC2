import random
import time
from pathlib import Path
import json
from collections import defaultdict

def synthesize(data):
    pass

def read_files():
    aggregate = defaultdict(list)
    curr = Path(__file__).parent / "metrics"

    for i, file in enumerate(curr.glob("*.json")):
        with open(file,"r") as metric_file:
            loaded = json.load(metric_file)
            for key,value in loaded.items():
                aggregate[f"{i}_{key}"] = value

    return aggregate
            


def run_clients(iterations,clients):
    for i in range(iterations):
        # generate and run clients
        pass

def main():
    lower_bound = 10
    upper_bound = 60
    iterations = random.randint(lower_bound,upper_bound)
    clients = random.randint(lower_bound,upper_bound)
    
    start_time = time.time()
    run_clients(iterations, clients)
    end_time = time.time()
    data = read_files()
    stats = synthesize(data)
    elapsed_time = end_time - start_time
    print("Elapsed time: {:.2f} seconds".format(elapsed_time))





if __name__ == "__main__":
    main()