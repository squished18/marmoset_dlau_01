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

  return 0;
}

PROG

open(my $temp, '>', 'temp.cpp');
print $temp $test_prog;
close $temp;

`make temp`;

my $output = `./temp`;
print $output;
ok($? == 0 && $output =~ /^$/, '100000 small allocations and frees');

`make clean`;
`rm temp.cpp`;
