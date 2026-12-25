/*
 * Name        : bs_treet.h
 * Author      : Travis Peebles
 * Description : class BSTreeT.
 *               Templated binary search tree class
 */

#ifndef BS_TREET_H
#define BS_TREET_H

#include <iostream>
#include <sstream>
#include <string>
#include "bs_nodet.h"

using std::string;
using std::stringstream;

template<class T>
class BSTreeT {
 public:
  BSTreeT();
  virtual ~BSTreeT();
  unsigned int GetSize() const;
  void Clear();
  unsigned int Insert(T contents);
  bool Exists(T looking_for);
  int Remove(T remove_me);
  BSTNodeT<T>* Get(T contents);
  string ToStringForwards();
  string ToStringBackwards();
  T FindMin();

 private:
  void Clear(BSTNodeT<T>* node);
  unsigned int Insert(T contents, BSTNodeT<T>*& node);
  bool Exists(T looking_for, BSTNodeT<T>* node);
  int Remove(T remove_me, BSTNodeT<T>*& node);
  BSTNodeT<T>* Get(T contents, BSTNodeT<T>* node);
  string ToStringForwards(BSTNodeT<T>* node);
  string ToStringBackwards(BSTNodeT<T>* node);
  T FindMin(BSTNodeT<T>* node);

  unsigned int size_;
  BSTNodeT<T>* root_;
};

template<typename T>
BSTreeT<T>::BSTreeT()
  : size_(0),
    root_(NULL) {
}

template<typename T>
BSTreeT<T>::~BSTreeT() {
  Clear();
}

template<typename T>
unsigned int BSTreeT<T>::GetSize() const {
  return size_;
}

template<typename T>
void BSTreeT<T>::Clear() {
  Clear(root_);
  root_ = NULL;
  size_ = 0;
}

template<typename T>
unsigned int BSTreeT<T>::Insert(T contents) {
  return Insert(contents, root_);
}

template<typename T>
bool BSTreeT<T>::Exists(T looking_for) {
  return Exists(looking_for, root_);
}

template<typename T>
int BSTreeT<T>::Remove(T remove_me) {
  return Remove(remove_me, root_);
}

template<typename T>
BSTNodeT<T>* BSTreeT<T>::Get(T contents) {
  return Get(contents, root_);
}

template<typename T>
string BSTreeT<T>::ToStringForwards() {
  return ToStringForwards(root_);
}

template<typename T>
string BSTreeT<T>::ToStringBackwards() {
  return ToStringBackwards(root_);
}


// Private functions
template<typename T>
void BSTreeT<T>::Clear(BSTNodeT<T>* node) {
  if (node != NULL) {
    Clear(node->GetLeft());
    Clear(node->GetRight());
    delete node;
    node = NULL;
    size_--;
  }
}

template<typename T>
unsigned int BSTreeT<T>::Insert(T contents, BSTNodeT<T>*& node) {
  if (node == NULL) {
    node = new BSTNodeT<T>(contents);
    node->IncremenCount();
    size_++;
    return 1;
  } else if (contents < node->GetContents()) {
    return Insert(contents, node->GetLeft());
  } else if (contents > node->GetContents()) {
    return Insert(contents, node->GetRight());
  } else {
    node->IncremenCount();
    return 2;
  }
}

template<typename T>
bool BSTreeT<T>::Exists(T looking_for, BSTNodeT<T>* node) {
  if (node == NULL) {
    return false;
  } else if (looking_for == node->GetContents()) {
    return true;
  } else if (looking_for < node->GetContents()) {
    return Exists(looking_for, node->GetLeft());
  } else {
    return Exists(looking_for, node->GetRight());
  }
}

template<typename T>
int BSTreeT<T>::Remove(T remove_me, BSTNodeT<T>*& node) {
  if (node == NULL) {
    return -1;
  } else if (node->GetContents() == remove_me) {
    node->DecrementCount();
    if (node->GetCount() > 0) {
      return 1;
    }
    if (node->GetLeft() == NULL && node->GetRight() == NULL) {
      delete node;
      node = NULL;
      size_--;
      return 0;
    } else if (node->GetLeft() == NULL) {
      BSTNodeT<T>* temp_node = node;
      node = node->GetRight();
      delete temp_node;
      temp_node = NULL;
      size_--;
      return 0;
    } else if (node->GetRight() == NULL) {
      BSTNodeT<T>* temp_node = node;
      node = node->GetLeft();
      delete temp_node;
      temp_node = NULL;
      size_--;
      return 0;
    } else {
      T min_value = FindMin(node->GetRight());
      node->SetContents(min_value);
      node->IncremenCount();
      if (Remove(min_value, node->GetRight()) == 0) {
        size_--;
      }
      return 0;
    }
  } else if (remove_me > node->GetContents()) {
    return Remove(remove_me, node->GetRight());
  } else {
    return Remove(remove_me, node->GetLeft());
  }
}

template<typename T>
BSTNodeT<T>* BSTreeT<T>::Get(T contents, BSTNodeT<T>* node) {
  if (node == NULL) {
    return NULL;
  } else if (contents == node->GetContents()) {
    return node;
  } else if (contents < node->GetContents()) {
    return Get(contents, node->GetLeft());
  } else {
    return Get(contents, node->GetRight());
  }
}

template<typename T>
string BSTreeT<T>::ToStringForwards(BSTNodeT<T>* node) {
  stringstream ss;
  if (node != NULL) {
    string left = ToStringForwards(node->GetLeft());
    string right = ToStringForwards(node->GetRight());
    if (left.length() > 0) {
      ss << left << ", ";
    }
    ss << node->GetContents();
    if (right.length() > 0) {
      ss << ", " << right;
    }
  }
  return ss.str();
}

template<typename T>
string BSTreeT<T>::ToStringBackwards(BSTNodeT<T>* node) {
  stringstream ss;
  if (node != NULL) {
    string right = ToStringBackwards(node->GetRight());
    string left = ToStringBackwards(node->GetLeft());
    if (right.length() > 0) {
      ss << right << ", ";
    }
    ss << node->GetContents();
    if (left.length() > 0) {
      ss << ", " << left;
    }
  }
  return ss.str();
}

template<typename T>
T BSTreeT<T>::FindMin(BSTNodeT<T>* node) {
  if (node == NULL) {
    return T();
  } else if (node->GetLeft() == NULL) {
    return node->GetContents();
  } else {
    return FindMin(node->GetLeft());
  }
}

template<typename T>
T BSTreeT<T>::FindMin() {
  return FindMin(root_);
}

#endif  // BS_TREET_H
