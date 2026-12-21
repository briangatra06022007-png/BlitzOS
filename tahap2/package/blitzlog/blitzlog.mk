BLITZLOG_VERSION = 1.0
BLITZLOG_SITE = $(TOPDIR)/../BlitzOS/tahap2/package/blitzlog/src
BLITZLOG_SITE_METHOD = local

define BLITZLOG_BUILD_CMDS
$(MAKE) -C $(@D) $(LINUX_MAKE_FLAGS) KDIR=$(LINUX_DIR) modules
endef

define BLITZLOG_INSTALL_TARGET_CMDS
$(INSTALL) -D -m 0644 $(@D)/blitzlog.ko $(TARGET_DIR)/lib/modules/$(LINUX_VERSION_PROBED)/extra/blitzlog.ko
endef

$(eval $(kernel-module))
$(eval $(generic-package))
