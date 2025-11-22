#ifndef KERNSEM_H_
#define KERNSEM_H_

#include "lists.h"
#include "semaphor.h"

class KernelSem {
public:
	KernelSem(int initialValue);
	virtual ~KernelSem();

	virtual int synchronizedWait(Time maxTimeToWait);
	virtual void synchronizedSignal();


	void updateOnTick() volatile;


	int val;


	BlockedOnSemPCBList* blockedPCBs;
protected:
	void block(Time maxTimeToWait);
	void unblock();
};

#endif /* KERNSEM_H_ */
