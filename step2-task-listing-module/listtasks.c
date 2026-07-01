#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>

int listtasks_init(void)
{
   struct task_struct *task;

   for_each_process(task) {
      printk(KERN_INFO "Name: %s, PID: %d, State: %ld\n",
             task->comm, task->pid, task->state);
   }

   return 0;
}

void listtasks_exit(void)
{
   printk(KERN_INFO "Removing List Tasks Module\n");
}

module_init(listtasks_init);
module_exit(listtasks_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("List Tasks Module");
MODULE_AUTHOR("SG");
