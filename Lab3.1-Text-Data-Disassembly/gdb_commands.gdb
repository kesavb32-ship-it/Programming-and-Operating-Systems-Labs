set pagination off
break 22
run
info files
print &data_global_var
x/wx &data_global_var
print text_string_literal
x/s text_string_literal
print &text_string_literal
# extra commands: raw bytes (byte order) and disassembly
x/4xb &data_global_var
disassemble /r check_execution
continue
quit
