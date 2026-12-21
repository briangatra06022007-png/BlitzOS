#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/mutex.h>

#define DEVICE_NAME "blitzlog"
#define RING_SIZE 4096
#define TOKEN_STR "KELOMPOK4-IK25A-OO4"

static dev_t dev_num;
static struct cdev blitz_cdev;
static struct class *blitz_class;
static char ring_buf[RING_SIZE];
static size_t head = 0, tail = 0, count = 0;
static DEFINE_MUTEX(ring_lock);

static int blitz_open(struct inode *inode, struct file *file) { return 0; }
static int blitz_release(struct inode *inode, struct file *file) { return 0; }

static ssize_t blitz_write(struct file *file, const char __user *buf, size_t len, loff_t *off) {
    size_t i;
    char ch;
    mutex_lock(&ring_lock);
    for (i = 0; i < len; i++) {
        if (copy_from_user(&ch, buf + i, 1)) {
            mutex_unlock(&ring_lock);
            return -EFAULT;
        }
        ring_buf[head] = ch;
        head = (head + 1) % RING_SIZE;
        if (count == RING_SIZE)
            tail = (tail + 1) % RING_SIZE;
        else
            count++;
    }
    mutex_unlock(&ring_lock);
    return len;
}

static ssize_t blitz_read(struct file *file, char __user *buf, size_t len, loff_t *off) {
    char kbuf[512];
    int prefix_len;
    size_t to_copy = 0;

    mutex_lock(&ring_lock);
    prefix_len = scnprintf(kbuf, sizeof(kbuf), "[%s] ", TOKEN_STR);
    while (to_copy < len && (size_t)prefix_len + to_copy < sizeof(kbuf) && count > 0) {
        kbuf[prefix_len + to_copy] = ring_buf[tail];
        tail = (tail + 1) % RING_SIZE;
        count--;
        to_copy++;
    }
    mutex_unlock(&ring_lock);

    if (to_copy == 0 && *off > 0)
        return 0;
    if (copy_to_user(buf, kbuf, prefix_len + to_copy))
        return -EFAULT;
    *off += prefix_len + to_copy;
    return prefix_len + to_copy;
}

static const struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = blitz_open,
    .release = blitz_release,
    .read = blitz_read,
    .write = blitz_write,
};

static int __init blitz_init(void) {
    if (alloc_chrdev_region(&dev_num, 0, 1, DEVICE_NAME) < 0)
        return -ENOMEM;
    cdev_init(&blitz_cdev, &fops);
    if (cdev_add(&blitz_cdev, dev_num, 1) < 0)
        goto err_region;
    blitz_class = class_create(THIS_MODULE, DEVICE_NAME);
    if (IS_ERR(blitz_class))
        goto err_cdev;
    device_create(blitz_class, NULL, dev_num, NULL, DEVICE_NAME);
    pr_info("blitzlog loaded (%s)\n", TOKEN_STR);
    return 0;
err_cdev:
    cdev_del(&blitz_cdev);
err_region:
    unregister_chrdev_region(dev_num, 1);
    return -1;
}

static void __exit blitz_exit(void) {
    device_destroy(blitz_class, dev_num);
    class_destroy(blitz_class);
    cdev_del(&blitz_cdev);
    unregister_chrdev_region(dev_num, 1);
}

module_init(blitz_init);
module_exit(blitz_exit);
MODULE_LICENSE("GPL");
