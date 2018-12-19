#!/usr/bin/env perl

use Test::More;

plan tests => 2;

my $test_prog = <<'PROG';

#include "MemCheck.hpp"

int main(void)
{
  int *a = new int;

  delete[] a;
  return 0;
}

PROG

open(my $temp, '>', 'temp.cpp');
print $temp $test_prog;
close $temp;

`make temp`;

my $output = `./temp`;
ok($output =~ /Tried to use delete/, 'Detected use of incorrect delete');

`make clean`;
`rm temp.cpp`;

my $test_prog = <<'PROG';

#include "MemCheck.hpp"

int main(void)
{
  int *a = new int[5];

  delete a;
  return 0;
}

PROG

open(my $temp, '>', 'temp.cpp');
print $temp $test_prog;
close $temp;

`make temp`;

my $output = `./temp`;
ok($output =~ /Tried to use delete/, 'Detected use of incorrect delete');

`make clean`;
`rm temp.cpp`;
