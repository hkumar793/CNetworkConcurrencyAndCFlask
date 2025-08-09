#include "civetweb.h"
#include "functions.h"
#include "functionslist.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 256

typedef struct {
	const char *key;
	int value;
} HashNode;

typedef struct {
	HashNode *nodes[TABLE_SIZE];
} HashTable;

HashTable *url_map;
HashTable *create_hash_table();
unsigned int hash(const char *key);
void insert(HashTable *table, const char *key, int value);
int search(HashTable *table, const char *key);
void free_table(HashTable *table);

// Create a new hash table
HashTable *
create_hash_table()
{
	HashTable *table = malloc(sizeof(HashTable));
	if (!table)
		return NULL;

	for (int i = 0; i < TABLE_SIZE; i++) {
		table->nodes[i] = NULL;
	}
	return table;
}

unsigned int
hash(const char *key)
{
	unsigned int hash = 0;
	while (*key) {
		hash = (hash << 5) + *key++;
	}
	return hash % TABLE_SIZE;
}

// Insert key-value pair into the hash table
void
insert(HashTable *table, const char *key, int value)
{
	unsigned int index = hash(key);
	HashNode *node = malloc(sizeof(HashNode));
	node->key = strdup(key);
	node->value = value;

	while (table->nodes[index] != NULL) {
		index = (index + 1) % TABLE_SIZE;
	}
	table->nodes[index] = node;
}

int
search(HashTable *table, const char *key)
{
	unsigned int index = hash(key);

	while (table->nodes[index] != NULL) {
		if (strcmp(table->nodes[index]->key, key) == 0) {
			return table->nodes[index]->value;
		}
		index = (index + 1) % TABLE_SIZE;
	}
	return -1;
}

void
free_table(HashTable *table)
{
	for (int i = 0; i < TABLE_SIZE; i++) {
		if (table->nodes[i]) {
			free((char *)table->nodes[i]->key);
			free(table->nodes[i]);
		}
	}
	free(table);
}


static int
begin_request_handler(struct mg_connection *conn)
{
	const struct mg_request_info *request_info = mg_get_request_info(conn);
	char content[100];
	const char *url = request_info->query_string;
	const char *uri = request_info->uri;
	int num = INT_MIN;
	char str[512];
	str[0] = '\0';

	if (url) {
		if (strstr(url, "num=") != NULL) {
			sscanf(strstr(url, "num=") + 4, "%d", &num);
		}
	}

	if (url) {
		if (strstr(url, "str=") != NULL) {
			sscanf(strstr(url, "str=") + 4, "%s", str);
		}
	}

	int index = search(url_map, strrchr(uri, '/'));

	char *src = str;
	char *dest = str;

	while (*src) {
		if (strncmp(src, "%20", 3) == 0) {
			*dest++ = ' ';
			src += 3;
		} else {
			*dest++ = *src++;
		}
	}
	*dest = '\0';


	if (uri == "")
		index = 0;

	if (index != -1) {
		const char *response_message;
		if (index == ROOT || index == HELLO) {
			response_message = function_list[index](NULL);
		} else if (index == HELLOWORLD || index == PINGPONG) {
			response_message =
			    function_list[index](str[0] == '\0' ? NULL : str);
		} else {
			response_message = function_list[index](
			    (num == INT_MIN) ? NULL
			                     : &num); // Pass the number for other functions
		}

		snprintf(content, sizeof(content), "%s", response_message);
	} else {
		snprintf(content, sizeof(content), "404 Not Found");
		mg_printf(conn,
		          "HTTP/1.1 404 Not Found\r\nContent-Length: %zu\r\n\r\n%s",
		          strlen(content),
		          content);
		return 1;
	}
	mg_printf(conn,
	          "HTTP/1.1 200 OK\r\n"
	          "Content-Type: text/plain\r\n"
	          "Content-Length: %zu\r\n" // Always set Content-Length
	          "\r\n"
	          "%s",
	          strlen(content),
	          content);

	return 1;
}

int
main(int argc, char *argv[])
{
	if (argc < 3) {
		fprintf(stderr, "Usage: %s <port> <num_threads>\n", argv[0]);
		return 1;
	}
	struct mg_context *ctx;
	struct mg_callbacks callbacks;

	const char *options[] = {
	    "listening_ports", argv[1], "num_threads", argv[2], NULL};

	url_map = create_hash_table();
	if (!url_map) {
		fprintf(stderr, "Failed to create hash table\n");
		return 1;
	}

	for (int i = 0; i < urlcount; i++)
		insert(url_map, list[i], i);

	memset(&callbacks, 0, sizeof(callbacks));
	callbacks.begin_request = begin_request_handler;

	// Start the web server.
	ctx = mg_start(&callbacks, NULL, options);
	if (!ctx) {
		fprintf(stderr, "Failed to start server\n");
		return 1;
	}

	// Wait until user hits "enter". Server is running in separate thread.
	// Navigating to http://localhost:8080 will invoke
	// begin_request_handler().
	getchar();

	// Stop the server.
	mg_stop(ctx);

	return 0;
}
