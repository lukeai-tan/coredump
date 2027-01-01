package main

import (
	"fmt"
	"time"
)

func main() {
	scheduler := NewScheduler(10)
	scheduler.Start()

	start := time.Now()

	for i := 1; i <= 10; i++ {
		id := i

		scheduler.Submit(Job{
			ID: id,
			Task: func() error {
				fmt.Printf("Job %d started\n", id)

				time.Sleep(2 * time.Second)

				fmt.Printf("Job %d completed\n", id)
				return nil
			},
		})
	}

	scheduler.Stop()

	fmt.Printf("All jobs completed in %v\n", time.Since(start))
}
