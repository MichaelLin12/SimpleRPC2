package main

import (
	"time"
	"os"
	"os/exec"
	"sync"
	"path/filepath"
    "encoding/json/v2"
	"io"
	"fmt"
	"slices"
	"math"
)

func tty(stats map[string]float64){
	for key, value := range stats {
		fmt.Printf("%s:%.3f\n",key,value)
	}
}

func synthesize(data map[string]any)(map[string]float64){
	stats := make(map[string]float64)

	timeData, ok := data["time"].(map[string]any)
	if !ok {
		fmt.Println("time is not a map")
		return nil
	}

	elapsed, ok := timeData["elapsed"].(float64)
	if !ok {
		fmt.Println("elapsed is not a float64")
		return nil
	}
	stats["Elapsed Time"] = elapsed
	latencies := make([]float64,0)
	var success float64 = 0
	var err float64 = 0

	for key,value := range data {
		if key == "time" {
			continue
		}

		metrics, ok := value.(map[string]any)
		if !ok {
        	continue
    	}

		success += metrics["success"].(float64)
		err += metrics["error"].(float64)

		if metrics["success"] != 0 {
			latencies = append(latencies,metrics["latency"].(float64))
		}
	}

	slices.Sort(latencies)
	sum_of_latencies := 0
	for x := range latencies {
		sum_of_latencies += x
	}

	stats["Throughput"] = success/stats["Elapsed Time"]
	stats["Error Rate"] = err/(success + err)
	stats["Mean Response Time"] = float64(sum_of_latencies)/float64(len(latencies))
    stats["p50"] = latencies[int32(math.Ceil(float64(len(latencies)) * 0.50))]
    stats["p95"] = latencies[int32(math.Ceil(float64(len(latencies)) * 0.95))]
    stats["p99"] = latencies[int32(math.Ceil(float64(len(latencies)) * 0.99))]

	return stats
}

func read_files()(map[string]any, error) {
 	aggregate := make(map[string]any)
	fp := filepath.Join(".","metrics")
	pattern := filepath.Join(fp,"*.json")

	files, err := filepath.Glob(pattern)
	if err != nil {
    	return nil, err
	}

	for _, file := range files {
		jsonFile, err := os.Open(file)
		if err != nil {
			fmt.Println(err)
			continue
		}

		defer jsonFile.Close()

		byteValue, err := io.ReadAll(jsonFile)

		if err != nil {
        	fmt.Println("Error reading file:", err)
        	return nil, err
    	}

		var result map[string]any
		err = json.Unmarshal([]byte(byteValue), &result)

		if err != nil {
        	fmt.Println("Error unmarshalling JSON:", err)
        	return nil, err
    	}

		for key, value := range result{
			aggregate[fmt.Sprintf("%s_%s",file,key)] = value
		}
	}

	return aggregate, nil
}

func run_clients(iterations int, clients int, args []string){
	var wg sync.WaitGroup

	for range iterations {
		for range clients {

			wg.Go(func() {
            	cmd := exec.Command(args[0],args[1:]...)
				err := cmd.Run()

				if err != nil {
					return
				}
        	})

		}
	}

	wg.Wait()
}

func main() {
	iterations := 10
	clients := 6

	start := time.Now()
	run_clients(iterations, clients, os.Args[1:])
	elapsed := time.Since(start)

	var data, err = read_files()

	if err != nil {
		fmt.Println("error reading files:", err)
		return
	}
	data["time"] = map[string]any{
		"elapsed": elapsed.Seconds(),
	}
	var stats = synthesize(data)
    tty(stats)
}