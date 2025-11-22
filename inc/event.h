#ifndef EVENT_H_
#define EVENT_H_

#include "IVTEntry.h"
#include "KernelEv.h"
#include "System.h"

typedef unsigned char IVTNo;

class Event {
public:
	Event (IVTNo ivtNo);
	~Event ();


	void wait ();

protected:
	friend class KernelEv;

	void signal(); // can call KernelEv

private:
	KernelEv* myImpl;
};


#define PREPAREENTRY(numEntry, callOld)\
void interrupt inter##numEntry(...);\
IVTEntry newEntry##numEntry(numEntry, inter##numEntry);\
void interrupt inter##numEntry(...) {\
	newEntry##numEntry.signal();\
	if (callOld == 1)\
		newEntry##numEntry.callOldISR();\
	if(System::preemptionEnabled) dispatch();\
};


#endif /* EVENT_H_ */
