#ifndef INTRPTS_H_
#define INTRPTS_H_


typedef void interrupt (*pInterrupt)(...);


void initializeTimerInterrupt();
void initializeDispatchInterrupt();
void initializeForkInterrupt();

void restoreTimerInterrupt();


void interrupt timerInterrupt(...);
void interrupt timerInterrupt1(...);

void interrupt dispatchInterrupt(...);

void interrupt forkInterrupt(...);



#endif /* INTRPTS_H_ */
