package main

import (
	"time"
	"os"
	"os/exec"
	"sync"
)

func read_files(){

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

	//var data = read_files()
    //data['time'] = {'start_time':start_time, "end_time":end_time}
	//var stats = synthesize(data)
    //tty(stats)
}