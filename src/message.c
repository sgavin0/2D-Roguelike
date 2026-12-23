#include <stddef.h>
#include "message.h"

static const char* message_stack[MAX_MESSAGE_COUNT];
static int message_pos = 0;

const char* message_pop() {
	const char* message = message_stack[message_pos];
	message_stack[message_pos] = NULL;
	if(message_pos != 0)
		message_pos--;
	return message;
}

void message_push(const char* new_message) {
	if(message_pos >= MAX_MESSAGE_COUNT)
		return;
	if(new_message == NULL)
		return;
	message_pos++;
	message_stack[message_pos] = new_message;
}

