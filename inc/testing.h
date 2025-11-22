#ifndef TESTING_H_
#define TESTING_H_


#include "thread.h"
#include "semaphor.h"

extern volatile int preemption_enabled;
extern volatile int context_switch_requested;

class testThread : public Thread {
public:
	testThread(StackSize ss, Time ts);
	virtual Thread* clone() const;
	~testThread();
protected:
	virtual void run();

};

class WaitingThread : public Thread {
public:
	WaitingThread();
	virtual Thread* clone() const;
	~WaitingThread();
protected:
	virtual void run();

};

class SignalingThread : public Thread {
public:
	SignalingThread();
	virtual Thread* clone() const;
	~SignalingThread();
protected:
	virtual void run();

};

#endif /* TESTING_H_ */
