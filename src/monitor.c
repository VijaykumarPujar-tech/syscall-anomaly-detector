/*#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/sched.h>
#include <linux/string.h>

static struct kprobe kp;

static int handler_pre(struct kprobe *p, struct pt_regs *regs)
{
    if (current->pid > 1000) {

        if (
            strcmp(current->comm, "sudo") != 0 &&
            strcmp(current->comm, "dmesg") != 0 &&
            strcmp(current->comm, "systemd-logind") != 0
        ) {

            if (tracked_pid == -1) {
                tracked_pid = current->pid;
            }

            if (current->pid == tracked_pid) {

                syscall_count++;

                printk(KERN_INFO
                       "PID: %d | Process: %s | Count: %d\n",
                       current->pid,
                       current->comm,
                       syscall_count);

                if (syscall_count > 20) {

                    printk(KERN_ALERT
                           "ANOMALY DETECTED for PID %d (%s)\n",
                           current->pid,
                           current->comm);
                }
            }
        }
    }

    return 0;
}

static int __init monitor_start(void)
{
    kp.symbol_name = "do_sys_openat2";

    kp.pre_handler = handler_pre;

    if (register_kprobe(&kp) < 0) {
        printk(KERN_INFO "Failed to register kprobe\n");
        return -1;
    }

    printk(KERN_INFO "Kprobe registered\n");

    return 0;
}

static void __exit monitor_end(void)
{
    unregister_kprobe(&kp);

    printk(KERN_INFO "Kprobe removed\n");
}

module_init(monitor_start);
module_exit(monitor_end);

MODULE_LICENSE("GPL");

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/sched.h>
#include <linux/string.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Team Project");
MODULE_DESCRIPTION("System Call Anomaly Detector");

static struct kprobe kp;

/* Track one process 
static int tracked_pid = -1;
static int syscall_count = 0;

/* Threshold for anomaly 
#define THRESHOLD 20

static int handler_pre(struct kprobe *p, struct pt_regs *regs)
{
    /* Track only ls command 

    if (strcmp(current->comm, "ls") == 0) {

        syscall_count++;

        printk(KERN_INFO
               "PID: %d | Process: %s | Open Count: %d\n",
               current->pid,
               current->comm,
               syscall_count);

        if (syscall_count > THRESHOLD) {

            printk(KERN_ALERT
                   "ANOMALY DETECTED -> PID: %d | Process: %s\n",
                   current->pid,
                   current->comm);
        }
    }

    return 0;
}
/* Module load 
static int __init monitor_start(void)
{
    kp.symbol_name = "do_sys_openat2";

    kp.pre_handler = handler_pre;

    if (register_kprobe(&kp) < 0) {

        printk(KERN_ALERT
               "Failed to register kprobe\n");

        return -1;
    }

    printk(KERN_INFO
           "System Call Monitor Loaded\n");

    return 0;
}

/* Module unload 
static void __exit monitor_end(void)
{
    unregister_kprobe(&kp);

    printk(KERN_INFO
           "System Call Monitor Removed\n");
}

module_init(monitor_start);
module_exit(monitor_end);
*/

/*#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/sched.h>
#include <linux/string.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Team Project");
MODULE_DESCRIPTION("System Call Anomaly Detector");

#define THRESHOLD 20

static struct kprobe kp;


static int syscall_count = 0;
static pid_t tracked_pid = -1;
static char tracked_process[64] = "None";


#define PROC_NAME "anomaly_monitor"

static char proc_buffer[256];


static ssize_t proc_read(struct file *file,
                         char __user *user_buffer,
                         size_t count,
                         loff_t *ppos)
{
    int len;

    len = snprintf(proc_buffer,
                   sizeof(proc_buffer),

                   "===== System Call Anomaly Detector =====\n"
                   "Tracked Process : %s\n"
                   "PID             : %d\n"
                   "Open Count      : %d\n"
                   "Threshold       : %d\n"
                   "Status          : %s\n",

                   tracked_process,
                   tracked_pid,
                   syscall_count,
                   THRESHOLD,

                   (syscall_count > THRESHOLD) ?
                   "ANOMALY DETECTED" :
                   "NORMAL");

    return simple_read_from_buffer(user_buffer,
                                   count,
                                   ppos,
                                   proc_buffer,
                                   len);
}


static const struct proc_ops proc_fops = {
    .proc_read = proc_read,
};


static int handler_pre(struct kprobe *p, struct pt_regs *regs)
{

    if (strcmp(current->comm, "ls") == 0) {

        syscall_count++;

        tracked_pid = current->pid;

        strncpy(tracked_process,
                current->comm,
                sizeof(tracked_process));

        printk(KERN_INFO
               "PID: %d | Process: %s | Open Count: %d\n",
               current->pid,
               current->comm,
               syscall_count);

        if (syscall_count > THRESHOLD) {

            printk(KERN_ALERT
                   "ANOMALY DETECTED -> PID: %d | Process: %s\n",
                   current->pid,
                   current->comm);
        }
    }

    return 0;
}


static int __init monitor_start(void)
{

    kp.symbol_name = "do_sys_openat2";
    kp.pre_handler = handler_pre;

    if (register_kprobe(&kp) < 0) {

        printk(KERN_ALERT
               "Failed to register kprobe\n");

        return -1;
    }



    proc_create(PROC_NAME,
                0,
                NULL,
                &proc_fops);

    printk(KERN_INFO
           "System Call Monitor Loaded\n");

    return 0;
}
*/
/* MODULE UNLOAD */
/*static void __exit monitor_end(void)
{
    unregister_kprobe(&kp);

    remove_proc_entry(PROC_NAME, NULL);

    printk(KERN_INFO
           "System Call Monitor Removed\n");
}

module_init(monitor_start);
module_exit(monitor_end);
*/
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/sched.h>
#include <linux/string.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Team Project");
MODULE_DESCRIPTION("Advanced System Call Anomaly Detector");

#define MAX_PROCESSES 100
static int threshold = 20;

/* Process structure */

struct process_info {
    pid_t pid;
    char name[32];
    int syscall_count;
    int fail_count;
    int anomaly;
};

/* Process table */

static struct process_info process_table[MAX_PROCESSES];

static int process_count = 0;

static struct kprobe kp;

/* PROC FILE */

#define PROC_NAME "anomaly_monitor"
#define PROC_THRESHOLD "anomaly_threshold"
static char proc_buffer[4096];
static char threshold_buffer[64];

/* FIND PROCESS */

static int find_process(pid_t pid)
{
    int i;

    for (i = 0; i < process_count; i++) {

        if (process_table[i].pid == pid)
            return i;
    }

    return -1;
}

/* ADD PROCESS */

static void add_process(pid_t pid, const char *name)
{
    if (process_count >= MAX_PROCESSES)
        return;

    process_table[process_count].pid = pid;

    strncpy(process_table[process_count].name,
            name,
            sizeof(process_table[process_count].name));

    process_table[process_count].syscall_count = 0;
    process_table[process_count].fail_count = 0;

    process_table[process_count].anomaly = 0;

    process_count++;
}
/* FILTER USER PROCESSES */

static int is_monitored_process(const char *name)
{
    if (
        strcmp(name, "ls") == 0 ||
        strcmp(name, "cat") == 0 ||
        strcmp(name, "nano") == 0 ||
        strcmp(name, "bash") == 0 ||
        strcmp(name, "python3") == 0 ||
        strcmp(name, "gcc") == 0
    ) {
        return 1;
    }

    return 0;
}

/* KPROBE HANDLER */

static int handler_pre(struct kprobe *p,
                       struct pt_regs *regs)
{
    int index;

    /* Ignore kernel/system processes */

    if (!is_monitored_process(current->comm))
         return 0;

    index = find_process(current->pid);

    /* New process */

    if (index == -1) {

        add_process(current->pid,
                    current->comm);

        index = process_count - 1;
    }

    /* Update syscall count */

    process_table[index].syscall_count++;
/* Detect suspicious file access */

if (strstr(current->comm, "cat") != NULL) {

    process_table[index].fail_count++;

    printk(KERN_WARNING
           "Failed Access Attempt -> PID: %d | Process: %s | Fail Count: %d\n",

           process_table[index].pid,

           process_table[index].name,

           process_table[index].fail_count);
}
    /* Detect anomaly */

    if (process_table[index].syscall_count > threshold) {

        process_table[index].anomaly = 1;

        printk(KERN_ALERT
               "ANOMALY DETECTED -> PID: %d | Process: %s | Count: %d\n",

               process_table[index].pid,
               process_table[index].name,
               process_table[index].syscall_count);
    }

    return 0;
}

/* PROC READ */

static ssize_t proc_read(struct file *file,
                         char __user *user_buffer,
                         size_t count,
                         loff_t *ppos)
{
    int len = 0;

    int i;

    len += sprintf(proc_buffer + len,
                   "PID\tPROCESS\tCOUNT\tFAILS\tSTATUS\n");

    len += sprintf(proc_buffer + len,
                   "---------------------------------------\n");

    for (i = 0; i < process_count; i++) {

        len += sprintf(proc_buffer + len,

                       "%d\t%s\t%d\t%d\t%s\n",

                       process_table[i].pid,

                       process_table[i].name,

                       process_table[i].syscall_count,
                       process_table[i].fail_count,

                       process_table[i].anomaly ?
                       "ANOMALY" :
                       "NORMAL");
    }

    return simple_read_from_buffer(user_buffer,
                                   count,
                                   ppos,
                                   proc_buffer,
                                   len);
}

/* PROC OPS */
/* READ THRESHOLD */

static ssize_t threshold_read(struct file *file,
                              char __user *user_buffer,
                              size_t count,
                              loff_t *ppos)
{
    int len;

    len = sprintf(threshold_buffer,
                  "Current Threshold: %d\n",
                  threshold);

    return simple_read_from_buffer(user_buffer,
                                   count,
                                   ppos,
                                   threshold_buffer,
                                   len);
}
/* WRITE THRESHOLD */

static ssize_t threshold_write(struct file *file,
                               const char __user *user_buffer,
                               size_t count,
                               loff_t *ppos)
{
    char buffer[16];

    if (count > 15)
        count = 15;

    if (copy_from_user(buffer,
                       user_buffer,
                       count))
        return -EFAULT;

    buffer[count] = '\0';

    kstrtoint(buffer,
              10,
              &threshold);

    printk(KERN_INFO
           "Threshold Updated: %d\n",
           threshold);

    return count;
}
static const struct proc_ops proc_fops = {
    .proc_read = proc_read,
};
static const struct proc_ops threshold_fops = {
    .proc_read = threshold_read,
    .proc_write = threshold_write,
};

/* MODULE LOAD */

static int __init monitor_start(void)
{
    kp.symbol_name = "do_sys_openat2";

    kp.pre_handler = handler_pre;

    if (register_kprobe(&kp) < 0) {

        printk(KERN_ALERT
               "Failed to register kprobe\n");

        return -1;
    }

    proc_create(PROC_NAME,
                0,
                NULL,
                &proc_fops);
    proc_create(PROC_THRESHOLD,
            0666,
            NULL,
            &threshold_fops);

    printk(KERN_INFO
           "Advanced Monitor Loaded\n");

    return 0;
}

/* MODULE UNLOAD */

static void __exit monitor_end(void)
{
    unregister_kprobe(&kp);

    remove_proc_entry(PROC_NAME, NULL);
    remove_proc_entry(PROC_THRESHOLD, NULL);

    printk(KERN_INFO
           "Advanced Monitor Removed\n");
}

module_init(monitor_start);
module_exit(monitor_end);
