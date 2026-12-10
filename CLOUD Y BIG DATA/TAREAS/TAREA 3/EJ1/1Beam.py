#!/usr/bin/env python3
import argparse

import apache_beam as beam
from apache_beam.options.pipeline_options import PipelineOptions

parser = argparse.ArgumentParser()
parser.add_argument('--input-file', required=True)
parser.add_argument('--output-dir', required=True)
parser.add_argument('--word', default='zoroaster')
args, beam_args = parser.parse_known_args()

word = args.word.lower()

with beam.Pipeline(options=PipelineOptions(beam_args)) as p:
    (p
     | beam.io.ReadFromText(args.input_file)
     | beam.Filter(lambda line: word in line.lower())
     | beam.io.WriteToText(args.output_dir))
