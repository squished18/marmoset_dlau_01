#!/usr/bin/env perl

use Test::More;

plan tests => 1;

my $test_prog = <<'PROG';

#include "MemCheck.hpp"

int main(void)
{
  int arr[128];

  delete (int*)arr;

  return 0;
}

PROG

open(my $temp, '>', 'temp.cpp');
print $temp $test_prog;
close $temp;

`make temp`;

my $output = `./temp`;
ok($? != 0, 'Detected attempt to free invalid address');

`make clean`;
`rm temp.cpp`;
