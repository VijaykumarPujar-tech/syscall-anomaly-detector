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

#include <linux/kernel.h>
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

/* Monitoring data */
static int syscall_count = 0;
static pid_t tracked_pid = -1;
static char tracked_process[64] = "None";

/* Proc file */
#define PROC_NAME "anomaly_monitor"

static char proc_buffer[256];

/* PROC READ FUNCTION */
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

/* PROC OPERATIONS */
static const struct proc_ops proc_fops = {
    .proc_read = proc_read,
};

/* KPROBE HANDLER */
static int handler_pre(struct kprobe *p, struct pt_regs *regs)
{
    /* Track only ls command for demo */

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

/* MODULE LOAD */
static int __init monitor_start(void)
{
    /* Register kprobe */

    kp.symbol_name = "do_sys_openat2";
    kp.pre_handler = handler_pre;

    if (register_kprobe(&kp) < 0) {

        printk(KERN_ALERT
               "Failed to register kprobe\n");

        return -1;
    }

    /* Create proc entry */

    proc_create(PROC_NAME,
                0,
                NULL,
                &proc_fops);

    printk(KERN_INFO
           "System Call Monitor Loaded\n");

    return 0;
}

/* MODULE UNLOAD */
static void __exit monitor_end(void)
{
    unregister_kprobe(&kp);

    remove_proc_entry(PROC_NAME, NULL);

    printk(KERN_INFO
           "System Call Monitor Removed\n");
}

module_init(monitor_start);
module_exit(monitor_end);
