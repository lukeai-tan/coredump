package main

import (
	"fmt"
	"sync"
)

type Job struct {
	ID int
	Task func() error
}

type Scheduler struct {
	workers int
	jobs 	chan Job
	wg 		sync.WaitGroup
}

func NewScheduler(workers int) *Scheduler {
	return &Scheduler{workers: workers, jobs: make(chan Job, 5)}
}

func (s *Scheduler) consumeJob() {
	defer s.wg.Done()
	for job := range s.jobs {
		fmt.Printf("Consumed job %d\n", job.ID)
        job.Task()
	}
}

func (s *Scheduler) Submit(job Job) {
	s.jobs <- job	
}

func (s *Scheduler) Start() {
	for i := 0; i < s.workers; i++ {
		s.wg.Add(1)
		go s.consumeJob()
	}
}

func (s *Scheduler) Stop() {
	close(s.jobs)
	s.wg.Wait()
}
