// File: thread.h
#ifndef _thread_h_
#define _thread_h_

#include <iostream.h>

#include "System.h"
#include "lists.h"


class IdleThread;


class Thread {
public:

	void start();

	void waitToComplete();
	virtual ~Thread();


	static ID fork();

	static void exit();

	static void waitForForkChildren();

	virtual Thread* clone() const;

	ID getId();

	static ID getRunningId();
	static Thread * getThreadById(ID id);

protected:


	Thread(StackSize stackSize = defaultStackSize, Time timeSlice = defaultTimeSlice);

	virtual void run();

private:
	friend class PCB;
	friend class System;

	PCB* myPCB;
};


class MainUserThread : public Thread {
public:
	MainUserThread(int argc_, char* argv_[]);
	~MainUserThread();

	virtual Thread* clone() const;

	int getReturnValue() const;

protected:
	virtual void run();

private:
	int returnValue;
	int argc;
	char* *argv;
};


class IdleThread : public Thread {
public:
	IdleThread();
protected:
	virtual void run();
};

void dispatch ();


#endif
