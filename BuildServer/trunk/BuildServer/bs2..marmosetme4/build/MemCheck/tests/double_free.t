#!/usr/bin/env perl

use Test::More;

plan tests => 1;

my $test_prog = <<'PROG';

#include "MemCheck.hpp"

int main(void)
{
  int *a = new int;
  delete a;
  delete a;

  return 0;
}

PROG

open(my $temp, '>', 'temp.cpp');
print $temp $test_prog;
close $temp;

`make temp`;

my $output = `./temp`;
ok($? != 0, 'Detected double free');

`make clean`;
`rm temp.cpp`;
