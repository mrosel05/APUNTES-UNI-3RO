#!/usr/bin/env python3
import argparse

import apache_beam as beam
from apache_beam.options.pipeline_options import PipelineOptions

parser = argparse.ArgumentParser()
parser.add_argument('--input-file', required=True)
parser.add_argument('--output-dir', required=True)
args, beam_args = parser.parse_known_args()


def get_resource(line):
    tokens = line.split()
    for i in range(len(tokens) - 1):
        if tokens[i] == '"GET':
            return tokens[i + 1].split('?')[0]
    return None


with beam.Pipeline(options=PipelineOptions(beam_args)) as p:
    (p
     | beam.io.ReadFromText(args.input_file)
     | beam.Map(get_resource)
     | beam.Filter(lambda resource: resource is not None)
     | beam.Map(lambda resource: (resource, 1))
     | beam.CombinePerKey(sum)
     | beam.combiners.Top.Of(100, key=lambda kv: kv[1])
     | beam.FlatMap(lambda top: top)
     | beam.Map(lambda kv: f'{kv[0]} {kv[1]}')
     | beam.io.WriteToText(args.output_dir))
