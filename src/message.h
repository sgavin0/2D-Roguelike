#pragma once
#define MAX_MESSAGE_COUNT 30

const char* message_pop();
void message_push(const char* new_message);
