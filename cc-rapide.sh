#!/bin/sh
# Compilateur C passé à tomc par TOM_CC. PC : défaut. Mac M1 ou ARM : CPU="" 
exec clang "$@" -O3 ${CPU--march=x86-64-v3}
