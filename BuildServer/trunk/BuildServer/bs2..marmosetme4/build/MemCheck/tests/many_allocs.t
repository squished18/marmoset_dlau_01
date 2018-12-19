#!/usr/bin/env perl

use Test::More;

plan tests => 1;

my $test_prog = <<'PROG';

#include "MemCheck.hpp"

int main(void)
{
  int *a;

  for (int i = 0; i < 100000; ++i)
    a = new int;

  return 0;
}

PROG

open(my $temp, '>', 'temp.cpp');
print $temp $test_prog;
close $temp;

`make temp`;

my $output = `./temp`;
ok($? == 0 && $output =~ /^$/, '100000 small allocations');

`make clean`;
`rm temp.cpp`;
