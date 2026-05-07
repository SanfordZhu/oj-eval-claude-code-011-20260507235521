#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {
/**
 * @brief a container like std::priority_queue which is a heap internal.
 * **Exception Safety**: The `Compare` operation might throw exceptions for certain data.
 * In such cases, any ongoing operation should be terminated, and the priority queue should be restored to its original state before the operation began.
 */
template<typename T, class Compare = std::less<T>>
class priority_queue {
private:
	struct node {
		T data;
		node *left, *right;
		int dist; // Distance (null path length)

		node(const T &d) : data(d), left(nullptr), right(nullptr), dist(0) {}

		~node() {
			delete left;
			delete right;
		}
	};

	node *root;
	size_t sz;
	Compare cmp;

	// Helper function to calculate distance
	int getDist(node *n) const {
		return n ? n->dist : -1;
	}

	// Helper function to merge two nodes
	node* mergeNodes(node *a, node *b) {
		if (!a) return b;
		if (!b) return a;

		// Ensure a has the larger priority (for max heap)
		if (cmp(a->data, b->data)) {
			std::swap(a, b);
		}

		// Merge a with b's right subtree
		a->right = mergeNodes(a->right, b);

		// Maintain leftist property
		if (getDist(a->left) < getDist(a->right)) {
			std::swap(a->left, a->right);
		}

		// Update distance
		a->dist = getDist(a->right) + 1;

		return a;
	}

	// Helper function to copy a tree
	node* copyTree(node *n) {
		if (!n) return nullptr;
		node *newNode = new node(n->data);
		newNode->left = copyTree(n->left);
		newNode->right = copyTree(n->right);
		newNode->dist = n->dist;
		return newNode;
	}

	// Helper function to clear the tree
	void clearTree(node *n) {
		delete n;
	}

public:
	/**
	 * @brief default constructor
	 */
	priority_queue() : root(nullptr), sz(0) {}

	/**
	 * @brief copy constructor
	 * @param other the priority_queue to be copied
	 */
	priority_queue(const priority_queue &other) : root(nullptr), sz(0), cmp(other.cmp) {
		root = copyTree(other.root);
		sz = other.sz;
	}

	/**
	 * @brief deconstructor
	 */
	~priority_queue() {
		delete root;
	}

	/**
	 * @brief Assignment operator
	 * @param other the priority_queue to be assigned from
	 * @return a reference to this priority_queue after assignment
	 */
	priority_queue &operator=(const priority_queue &other) {
		if (this != &other) {
			delete root;
			root = copyTree(other.root);
			sz = other.sz;
			cmp = other.cmp;
		}
		return *this;
	}

	/**
	 * @brief get the top element of the priority queue.
	 * @return a reference of the top element.
	 * @throws container_is_empty if empty() returns true
	 */
	const T & top() const {
		if (empty()) {
			throw container_is_empty();
		}
		return root->data;
	}

	/**
	 * @brief push new element to the priority queue.
	 * @param e the element to be pushed
	 */
	void push(const T &e) {
		node *newNode = new node(e);

		try {
			root = mergeNodes(root, newNode);
			sz++;
		} catch (...) {
			delete newNode;
			throw;
		}
	}

	/**
	 * @brief delete the top element from the priority queue.
	 * @throws container_is_empty if empty() returns true
	 */
	void pop() {
		if (empty()) {
			throw container_is_empty();
		}

		node *oldRoot = root;
		root = mergeNodes(root->left, root->right);
		oldRoot->left = oldRoot->right = nullptr; // Prevent deletion of children
		delete oldRoot;
		sz--;
	}

	/**
	 * @brief return the number of elements in the priority queue.
	 * @return the number of elements.
	 */
	size_t size() const {
		return sz;
	}

	/**
	 * @brief check if the container is empty.
	 * @return true if it is empty, false otherwise.
	 */
	bool empty() const {
		return root == nullptr;
	}

	/**
	 * @brief merge another priority_queue into this one.
	 * The other priority_queue will be cleared after merging.
	 * The complexity is at most O(logn).
	 * @param other the priority_queue to be merged.
	 */
	void merge(priority_queue &other) {
		if (this == &other) return;

		root = mergeNodes(root, other.root);
		sz += other.sz;

		// Clear the other queue without deleting nodes (they're now part of this queue)
		other.root = nullptr;
		other.sz = 0;
	}
};

}

#endif