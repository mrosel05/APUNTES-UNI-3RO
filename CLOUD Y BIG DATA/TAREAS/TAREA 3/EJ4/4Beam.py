#!/usr/bin/env python3
import argparse

import apache_beam as beam
from apache_beam.options.pipeline_options import PipelineOptions

parser = argparse.ArgumentParser()
parser.add_argument('--input-file', required=True)
parser.add_argument('--output-dir', required=True)
args, beam_args = parser.parse_known_args()


def format_group(kv):
    average, movie_ids = kv
    ids = ', '.join(str(movie_id) for movie_id in sorted(movie_ids))
    return f'{average}\t[{ids}]'


with beam.Pipeline(options=PipelineOptions(beam_args)) as p:
    (p
     | beam.io.ReadFromText(args.input_file, skip_header_lines=1)
     | beam.Map(lambda line: (int(line.split(',')[1]), float(line.split(',')[2])))
     | beam.combiners.Mean.PerKey()
     | beam.Map(lambda kv: (f'{kv[1]:.1f}', kv[0]))
     | beam.GroupByKey()
     | beam.Map(format_group)
     | beam.io.WriteToText(args.output_dir))
