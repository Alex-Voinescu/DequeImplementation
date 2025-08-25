#pragma once
#include <vector>
#include <array>
#include <iostream>

template<class T=int>
struct Block
{

	static const int BLOCK_SIZE = 8;
	std::array<T,BLOCK_SIZE> data;
};

template<class T>
class Deque
{
public:
	Deque<T>();

	~Deque<T>();

	void resize();

	void push_front(T value);
	void push_back(T value);

	void pop_front();
	void pop_back();

	T& front();
	T& back();

	bool empty();
	void clear();

	int getSize();

	void insert(int index, T value);
	void remove(int index);

	T& at(int index);
	T& operator[](int index);
	void print();

private:
	static const int INITIAL_BLOCKS = 2;
	static  int BLOCK_POINTER_CAPACITY;
	std::vector<Block<T>*> blocks;
	int firstBlock, lastBlock;
	int firstPos, lastPos;
	int size;
};

template<class T>
int Deque<T>::BLOCK_POINTER_CAPACITY = 10;

template<class T>
Deque<T>::Deque()
{
	blocks.resize(BLOCK_POINTER_CAPACITY);
	int mid = BLOCK_POINTER_CAPACITY / 2;
	firstBlock = lastBlock = mid;

	blocks[firstBlock] = new Block<T>();
	blocks[lastBlock + 1] = new Block<T>();
	lastBlock++;
	firstPos = Block<T>::BLOCK_SIZE;
	lastPos = 0;
	size = 0;
}

template<class T>
Deque<T>::~Deque()
{
	for (int i = firstBlock;i <= lastBlock;i++)
	{
		delete[] blocks[i];
		blocks[i] = nullptr;
	}
}

template<class T>
void Deque<T>::resize()
{
	std::vector<Block<T>*> newBlocks;
	newBlocks.resize(BLOCK_POINTER_CAPACITY * 2);
	BLOCK_POINTER_CAPACITY *= 2;
	int newMid = BLOCK_POINTER_CAPACITY / 2;

	int poz = newMid - (firstBlock + lastBlock) / 2;

	for (int i = firstBlock;i <= lastBlock;i++)
		newBlocks[i + poz] = blocks[i];

	blocks = std::move(newBlocks);
	firstBlock += poz;
	lastBlock += poz;

}

template<class T>
void Deque<T>::push_front(T value)
{
	if (firstPos == 0 && firstBlock == 0)
		resize();
	if (firstPos < 1)
	{
		firstBlock--;
		blocks[firstBlock] = new Block<T>();
		firstPos = Block<T>::BLOCK_SIZE;
	}
	firstPos--;
	blocks[firstBlock]->data[firstPos] = value;
	size++;
}

template<class T>
void Deque<T>::push_back(T value)
{
	if (lastPos == Block<T>::BLOCK_SIZE && lastBlock + 1 >= blocks.size())
		resize();
	if (lastPos == Block<T>::BLOCK_SIZE)
	{
		lastBlock++;
		blocks[lastBlock] = new Block<T>();
		lastPos = 0;
	}
	blocks[lastBlock]->data[lastPos++] = value;
	size++;
}

template<class T>
void Deque<T>::pop_front()
{
	if (size == 0) return;

	firstPos++;
	size--;

	if (firstPos == Block<T>::BLOCK_SIZE)
	{
		delete blocks[firstBlock];
		blocks[firstBlock] = nullptr;
		firstBlock++;
		firstPos = 0;
	}
}

template<class T>
void Deque<T>::pop_back()
{
	if (size == 0) return;

	if (lastPos == 0)
	{
		delete blocks[lastBlock];
		blocks[lastBlock] = nullptr;
		lastBlock--;
		lastPos = Block<T>::BLOCK_SIZE;
	}
	lastPos--;
	size--;
}

template<class T>
T& Deque<T>::front()
{
	if (size == 0)
		throw std::out_of_range("deque is empty");
	return blocks[firstBlock]->data[firstPos];
}

template<class T>
T& Deque<T>::back()
{
	if (size == 0)
		throw std::out_of_range("deque is empty");
	return blocks[lastBlock]->data[lastPos - 1];
}

template<class T>
bool Deque<T>::empty()
{
	if (size == 0)
		return true;
	return false;
}

template<class T>
void Deque<T>::clear()
{
	for (int i = firstBlock;i <= lastBlock;i++)
	{
		if(blocks[i]!=nullptr)
			delete blocks[i];
		blocks[i] = nullptr;
	}

	int mid = BLOCK_POINTER_CAPACITY / 2;
	firstBlock = lastBlock = mid;

	blocks[firstBlock] = new Block<T>();
	blocks[lastBlock + 1] = new Block<T>();

	lastBlock++;
	firstPos = Block<T>::BLOCK_SIZE;
	lastPos = 0;
	size = 0;
}

template<class T>
int Deque<T>::getSize()
{
	return size;
}

template<class T>
void Deque<T>::insert(int index, T value)
{
	if (index < 0 || index >= size)
		throw std::out_of_range("Index out of range");
	push_back(back());

	for (int i = size - 2;i >= index;i--)
		(*this)[i + 1] = (*this)[i];

	(*this)[index] = value;
}

template<class T>
void Deque<T>::remove(int index)
{
	if (index < 0 || index >= size)
		throw std::out_of_range("Index out of range");

	for (int i = index;i < size - 1;i++)
		(*this)[i] = (*this)[i + 1];
	pop_back();
}

template<class T>
T& Deque<T>::at(int index)
{
	if (index < 0 || index >= size)
		throw std::out_of_range("Index out of range");

	int pozRelativa = firstPos + index;
	int nrBlock = firstBlock + pozRelativa / Block<T>::BLOCK_SIZE;
	int indexElem = pozRelativa % Block<T>::BLOCK_SIZE;

	return blocks[nrBlock]->data[indexElem];
}

template<class T>
T& Deque<T>::operator[](int index)
{
	return this->at(index);
}

template<class T>
void Deque<T>::print()
{
	for (int i = 0;i < size;i++)
		std::cout << (*this)[i] << " ";
	std::cout << '\n';
}
