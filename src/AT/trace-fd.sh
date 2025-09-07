#!/bin/bash

SESSION="full_fd_tracing"
TRACE_DIR="/tmp/lttng-traces-full"
OUTPUT_FILE="full_trace_out"

# Очистка
lttng destroy $SESSION 2>/dev/null
rm -f $OUTPUT_FILE

# Настройка сессии
lttng create $SESSION --output=$TRACE_DIR
lttng enable-event -u 'fd_tracing:*'
lttng add-context -u -t pid -t procname

# Запуск трассировки
lttng start

# Запуск программ с задержкой между ними
./pipe-example
sleep 0.5
./fifo-example
sleep 0.5

# Остановка и сохранение
lttng stop
babeltrace $TRACE_DIR > $OUTPUT_FILE
lttng destroy $SESSION

echo "Полная трассировка сохранена в $OUTPUT_FILE"
