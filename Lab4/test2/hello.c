
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/errno.h>

MODULE_AUTHOR("Anton Shapovalov");
MODULE_DESCRIPTION("Hello world kernel module with parameters and timestamps");
MODULE_LICENSE("GPL");

static uint hello_count = 1;
module_param(hello_count, uint, 0644);
MODULE_PARM_DESC(hello_count, "Number of Hello, world! messages");

struct hello_event {
	struct list_head list;
	ktime_t timestamp;
};

static LIST_HEAD(hello_events);

static int __init hello_init(void)
{
	struct hello_event *event;
	uint i;

	if (hello_count > 10) {
		pr_err("hello: hello_count cannot be greater than 10\n");
		return -EINVAL;
	}

	if (hello_count == 0 ||
	    (hello_count >= 5 && hello_count <= 10))
		pr_warn("hello: unusual hello_count value: %u\n",
			hello_count);

	for (i = 0; i < hello_count; i++) {
		event = kmalloc(sizeof(*event), GFP_KERNEL);
		if (!event) {
			struct hello_event *tmp;
			struct hello_event *next;

			list_for_each_entry_safe(event, next,
						 &hello_events, list) {
				list_del(&event->list);
				kfree(event);
			}
			return -ENOMEM;
		}

		event->timestamp = ktime_get();
		list_add_tail(&event->list, &hello_events);

		pr_emerg("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_event *event;
	struct hello_event *next;

	list_for_each_entry_safe(event, next, &hello_events, list) {
		pr_info("hello: event timestamp: %lld ns\n",
			(long long)ktime_to_ns(event->timestamp));

		list_del(&event->list);
		kfree(event);
	}
}

module_init(hello_init);
module_exit(hello_exit);
