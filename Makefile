CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = crashTech
# Compatible avec le depot GitHub et un dossier local a plat.
ifneq ($(wildcard code/src/main.c),)
SRC_DIR = code/src
INC_DIR = code/include
else
SRC_DIR = .
INC_DIR = .
endif
CPPFLAGS += -I$(INC_DIR)
SOURCES = $(addprefix $(SRC_DIR)/,main.c year_data.c age_data.c crashdata.c)
OBJECTS = $(SOURCES:.c=.o)
DEPS = $(OBJECTS:.o=.d)

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS) $(DEPS)

-include $(DEPS)
