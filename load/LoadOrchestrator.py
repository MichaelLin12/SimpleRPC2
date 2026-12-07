import random
import time
from pathlib import Path
import json
from collections import defaultdict
import subprocess as sp
import sys
import math

def synthesize(data):
    stats = defaultdict(float)
    stats["Elapsed Time"] = data['time']["end_time"] - data['time']["start_time"]
    latencies = []
    success = 0
    error = 0

    for key, value in data.items():
        if key == 'time':
            continue
        success += value['success']
        error += value['error']

        if value['success']:
            latencies.append(value['latency'])
    latencies = sorted(latencies)

    stats["Throughput"] = success/stats["Elapsed Time"]
    stats["Error Rate"] = error/(len(latencies))
    stats["Mean Response Time"] = sum(latencies)/(len(latencies))
    stats["p50"] = latencies[math.floor(len(latencies) * 0.50) - 1]
    stats["p95"] = latencies[math.floor(len(latencies) * 0.95) - 1]
    stats["p99"] = latencies[math.floor(len(latencies) * 0.99) - 1]

    return stats

def tty(stats):
    for key, value in stats.item():
        print(f"{key}: {value}")

def read_files():
    aggregate = defaultdict(dict)
    curr = Path(__file__).parent / "metrics"

    for i, file in enumerate(curr.glob("*.json")):
        with open(file,"r") as metric_file:
            loaded = json.load(metric_file)
            for key,value in loaded.items():
                aggregate[f"{i}_{key}"] = value

    return aggregate
            


def run_clients(iterations,clients,args):
    for i in range(iterations):
        while clients > 0:
            sp.call(args)
            clients -= 1


def main():
    lower_bound = 10
    upper_bound = 60
    iterations = random.randint(lower_bound,upper_bound)
    clients = random.randint(lower_bound,upper_bound)
    
    start_time = time.time()
    run_clients(iterations, clients,sys.argv[1:])
    end_time = time.time()
    data = read_files()
    data['time'] = {'start_time':start_time, "end_time":end_time}
    stats = synthesize(data)
    tty(stats)





if __name__ == "__main__":
    main()