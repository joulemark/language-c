CFLAGS_release := -std=c17 -O2

ifeq ($(CFLAGS_$(CONFIG)),)
$(error unknown CONFIG '$(CONFIG)')
endif

$(OUT)/app: nbody.c
	$(CC) $(CFLAGS_$(CONFIG)) -Wall -Wextra -Werror -o $@ $< -lm
