#!/usr/bin/env perl

use Test::More;

plan tests => 1;

my $test_prog = <<'PROG';

#include "MemCheck.hpp"

int main(void)
{
  delete (int*)0;

  return 0;
}

PROG

open(my $temp, '>', 'temp.cpp');
print $temp $test_prog;
close $temp;

`make temp`;

my $output = `./temp`;
ok($? == 0 && $output =~ /^$/, 'Allowed delete null');

`make clean`;
`rm temp.cpp`;
