 











#ifndef SEAMCHECK_HWFW_H
#define SEAMCHECK_HWFW_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

 
 
 
 

#define HFW_NAME_LEN   48
#define HFW_MAX_CLOCKS 16
#define HFW_MAX_SYNCS  16
#define HFW_MAX_REGS   64
#define HFW_MAX_WINDOWS 32
#define HFW_MAX_IRQS   32
#define HFW_MAX_STAGES 16
#define HFW_MAX_CHECKS 32
#define HFW_MAX_STATES 32
#define HFW_MAX_EVENTS 512
#define HFW_MAX_STEPS  512
#define HFW_MAX_VIOLATIONS 128
#define HFW_TRACE_DEPTH 8
#define HFW_TRACE_LINE 160

 
 
 

typedef enum { HFW_ACC_RO, HFW_ACC_RW, HFW_ACC_WO } HfwAccess;
typedef enum { HFW_IRQ_LEVEL, HFW_IRQ_EDGE } HfwIrqMode;

typedef struct {
    char name[HFW_NAME_LEN];
    unsigned long period_ps;  
} HfwClock;

typedef struct {
    char a[HFW_NAME_LEN];
    char b[HFW_NAME_LEN];
} HfwSyncPair;  

typedef struct {
    char name[HFW_NAME_LEN];
    unsigned long addr;
    HfwAccess access;
    unsigned long reset_value;
    char domain[HFW_NAME_LEN];  
    unsigned long busy_cycles;  

    char window[HFW_NAME_LEN];  
     
    unsigned long value;
    unsigned long busy_until;   
    unsigned long busy_from;    
    int busy_by;                
} HfwRegister;

typedef struct {
    char name[HFW_NAME_LEN];
    char event[HFW_NAME_LEN];  
    unsigned long min_cycles;
    unsigned long max_cycles;
} HfwWindow;

typedef struct {
    char name[HFW_NAME_LEN];
    char domain[HFW_NAME_LEN];
    int priority;  
    HfwIrqMode mode;
    int sync;  
     
    int asserted;
    int pending;
    int enabled;
    int serviced;  
    int ever_asserted;
    int missed_reported;  
    unsigned long last_assert_cycle;
} HfwIrq;

typedef struct {
    char name[HFW_NAME_LEN];
    char check[HFW_NAME_LEN];  
    char next[HFW_NAME_LEN];   
} HfwBootStage;

typedef struct {
    char name[HFW_NAME_LEN];
} HfwHwState;

 
 
 

typedef enum {
    HFW_EV_ASSERT,    
    HFW_EV_DEASSERT,  
    HFW_EV_BUSY,      
    HFW_EV_STATE,     
    HFW_EV_RESET      
} HfwEventKind;

typedef struct {
    unsigned long cycle;
    HfwEventKind kind;
    char target[HFW_NAME_LEN];
    unsigned long arg;
    int id;  
} HfwEvent;

 
 
 

typedef enum {
    HFW_ST_WRITE,        
    HFW_ST_READ,         
    HFW_ST_WAIT,         
    HFW_ST_IRQ_ENABLE,   
    HFW_ST_IRQ_DISABLE,  
    HFW_ST_HANDLE,       
    HFW_ST_CHECK,        
    HFW_ST_HANDOFF,      
    HFW_ST_SYNC,         

    HFW_ST_CRIT_ENTER,
    HFW_ST_CRIT_EXIT
} HfwStepKind;

typedef struct {
    unsigned long cycle;
    HfwStepKind kind;
    char target[HFW_NAME_LEN];
    unsigned long arg;
    int id;  
} HfwStep;

 
 
 

typedef struct {
    char core_clock[HFW_NAME_LEN];  
    int core_clock_set;

    HfwClock clocks[HFW_MAX_CLOCKS];
    int n_clocks;
    HfwSyncPair syncs[HFW_MAX_SYNCS];
    int n_syncs;
    HfwRegister regs[HFW_MAX_REGS];
    int n_regs;
    HfwWindow windows[HFW_MAX_WINDOWS];
    int n_windows;
    HfwIrq irqs[HFW_MAX_IRQS];
    int n_irqs;
    HfwBootStage stages[HFW_MAX_STAGES];
    int n_stages;
    HfwHwState states[HFW_MAX_STATES];
    int n_states;
    HfwEvent events[HFW_MAX_EVENTS];
    int n_events;
    HfwStep steps[HFW_MAX_STEPS];
    int n_steps;

     
    char checks_done[HFW_MAX_CHECKS][HFW_NAME_LEN];
    int n_checks_done;
    char cur_stage[HFW_NAME_LEN];  
    int in_crit;
    unsigned long window_last[HFW_MAX_WINDOWS];
    int window_seen[HFW_MAX_WINDOWS];
    char sync_armed[HFW_MAX_REGS + HFW_MAX_IRQS][HFW_NAME_LEN];
    int n_sync_armed;
} HfwModel;

 
 
 

typedef enum {
    HFW_V_RACE,          
    HFW_V_IRQ_MISSED,    
    HFW_V_IRQ_DOUBLE,    
    HFW_V_IRQ_ORDER,     
    HFW_V_IRQ_DISABLED,  
    HFW_V_CDC,           
    HFW_V_BOOT_CHECK,    
    HFW_V_BOOT_ORDER,    
    HFW_V_WINDOW         
} HfwViolationKind;

typedef struct {
    HfwViolationKind kind;
    unsigned long cycle;
    int step_id;   
    int event_id;  
    char entity[HFW_NAME_LEN];  
    char detail[256];
    char trace[HFW_TRACE_DEPTH][HFW_TRACE_LINE];
    int n_trace;
} HfwViolation;

typedef struct {
    HfwViolation items[HFW_MAX_VIOLATIONS];
    int n;
    int dropped;  
} HfwReport;

 
const char *hwfw_violation_kind_name(HfwViolationKind kind);

 
 
 

 
void hwfw_model_init(HfwModel *m);

 

int hwfw_model_parse_file(HfwModel *m, const char *path,
                          char *err, size_t err_len);

 


int hwfw_model_resolve(HfwModel *m, char *err, size_t err_len);

 
 
 

 

int hwfw_verify(HfwModel *m, HfwReport *rep);

#ifdef __cplusplus
}
#endif

#endif  
