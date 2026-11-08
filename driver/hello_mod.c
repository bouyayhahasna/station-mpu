#include <linux/module.h>
#include <linux/kernel.h>

static int __init hello_init(void)
{
    pr_info("hello_mod: charge\n");
    return 0;
}

static void __exit hello_exit(void)
{
    pr_info("hello_mod: decharge\n");
}

module_init(hello_init);
module_exit(hello_exit);
MODULE_LICENSE("GPL");
