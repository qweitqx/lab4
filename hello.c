
/*
 * Copyright (c) 2017, GlobalLogic Ukraine LLC
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    This product includes software developed by the GlobalLogic.
 * 4. Neither the name of the GlobalLogic nor the
 *    names of its contributors may be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY GLOBALLOGIC UKRAINE LLC ``AS IS`` AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL GLOBALLOGIC UKRAINE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>

MODULE_AUTHOR("Ivan");
MODULE_DESCRIPTION("Hello world kernel module with parameter and timing list");
MODULE_LICENSE("GPL");

static unsigned int repeat = 1;
module_param(repeat, uint, 0644);
MODULE_PARM_DESC(repeat, "Number of times to print 'Hello, world!'");

struct time_entry {
	struct list_head list;
	ktime_t time;
};

static LIST_HEAD(time_list);

static int __init hello_init(void)
{
	struct time_entry *entry;
	unsigned int i;

	pr_info("hello: init module with repeat=%u\n", repeat);

	if (repeat == 0 || (repeat >= 5 && repeat <= 10))
		pr_warn("hello: unusual repeat value: %u\n", repeat);

	if (repeat > 10) {
		pr_err("hello: invalid repeat value: %u (must be <=10)\n", repeat);
		return -EINVAL;
	}

	for (i = 0; i < repeat; i++) {
		entry = kmalloc(sizeof(*entry), GFP_KERNEL);
		if (!entry) {
			pr_err("hello: memory allocation failed\n");
			return -ENOMEM;
		}

		entry->time = ktime_get();
		list_add_tail(&entry->list, &time_list);
		pr_info("Hello, world! (%u)\n", i + 1);
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct time_entry *entry, *tmp;

	pr_info("hello: exit module, dumping timestamps\n");

	list_for_each_entry_safe(entry, tmp, &time_list, list) {
		pr_info("Time: %lld ns\n", ktime_to_ns(entry->time));
		list_del(&entry->list);
		kfree(entry);
	}
}

module_init(hello_init);
module_exit(hello_exit);
