#!/usr/bin/env perl

use Test::More;

plan tests => 1;

my $test_prog = <<'PROG';

#include "MemCheck.hpp"

#include <cstdio>

int main(void)
{
  int *a = new int[11];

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
ok($output =~ /Caught memory leak!/, 'Detected memory leak');

`make clean`;
`rm temp.cpp`;
