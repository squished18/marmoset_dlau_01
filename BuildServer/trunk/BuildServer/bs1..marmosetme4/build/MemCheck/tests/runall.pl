#!/usr/bin/env perl

use TAP::Harness;
my $harness = TAP::Harness->new();

my @tests = glob('*.t');
$harness->runtests(@tests);
