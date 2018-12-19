#!/usr/bin/env perl

use Test::More;

plan tests => 1;

my $test_prog = <<'PROG';

#include "MemCheck.hpp"

#include <cstdio>

int main(void)
{
  int *a;

  for (int i = 0; i < 100000; ++i) {
    a = new int;
    delete a;
  }

  if (MemCheck::check_memleak())
    std::printf("Caught memory leak!\n");

  return 0;
}

PROG

open(my $temp, '>', 'temp.cpp');
print $temp $test_prog;
close $temp;

`make temp`;

my $output = `./temp`;
ok($? == 0 && $output =~ /^$/, 'Avoided detecting memory leak when memory freed');

`make clean`;
`rm temp.cpp`;
