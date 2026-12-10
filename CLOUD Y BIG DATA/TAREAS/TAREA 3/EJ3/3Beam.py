#!/usr/bin/env python3
import argparse

import apache_beam as beam
from apache_beam.options.pipeline_options import PipelineOptions

parser = argparse.ArgumentParser()
parser.add_argument('--input-file', required=True)
parser.add_argument('--output-dir', required=True)
args, beam_args = parser.parse_known_args()


def min_max_count(kv):
    asin, timestamps = kv
    timestamps = list(timestamps)
    return f'{asin}\t{min(timestamps)}, {max(timestamps)}, {len(timestamps)}'


with beam.Pipeline(options=PipelineOptions(beam_args)) as p:
    (p
     | beam.io.ReadFromText(args.input_file, skip_header_lines=1)
     | beam.Map(lambda line: (line.split(',')[1], int(line.split(',')[3])))
     | beam.GroupByKey()
     | beam.Map(min_max_count)
     | beam.io.WriteToText(args.output_dir))
