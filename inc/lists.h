#ifndef LISTS_H_
#define LISTS_H_


typedef int ID;
typedef unsigned Time;


class PCB;
class KernelSem;


struct PCBListNode {
	PCBListNode(PCB* pcb_, PCBListNode* next_ = 0) {
		this->pcb = pcb_;
		this->next = next_;
	};
	PCB* pcb;
	PCBListNode* next;
};


class PCBList {
public:
	PCBList();
	~PCBList();

	void pushFront(PCB*);
	PCB* popFront();

	void addToBack(PCB*);

	PCB* searchListForID(ID id);

	PCBListNode* getHead() const {
		return head;
	}

private:
	PCBListNode* head;
	PCBListNode* tail;
};

struct KernSemListNode {

	KernSemListNode(KernelSem* semaphore_, KernSemListNode* next_ = 0) {
		this->semaphore = semaphore_;
		this->next = next_;
	};

	KernelSem* semaphore;
	KernSemListNode* next;

};

class KernSemList {
public:
	KernSemList();

	void pushFront(KernelSem*);

	KernelSem* popFront();
	void deleteAfter(KernSemListNode* p);

	KernSemListNode* getHead() const {
		return head;
	}

	void deleteKernelSem(KernelSem*);

	void updateAllOnTick() volatile;

private:
	KernSemListNode* head;
	KernSemListNode* tail;
};



class BlockedOnSemPCBList {
public:
	BlockedOnSemPCBList();
	~BlockedOnSemPCBList();


	void blockRunning(Time maxTimeToWait);

	void updateOnTick();

	void unblock();

private:
	PCBListNode* head;
	PCBListNode* tail;
};


#endif /* LISTS_H_ */
