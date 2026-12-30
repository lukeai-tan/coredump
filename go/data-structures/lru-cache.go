package main

import "fmt"

type Pair struct {
	Value int
	Node *Node
}

type LRUCache struct {
	Cache map[int]Pair
}
