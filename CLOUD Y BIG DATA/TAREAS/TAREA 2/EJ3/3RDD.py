from pyspark import SparkConf, SparkContext
import sys

conf = SparkConf().setAppName('MinMaxCount')
sc = SparkContext.getOrCreate(conf)

lines = sc.textFile(sys.argv[1])

def sin_cabecera(indice, lineas):
    if indice == 0:
        next(lineas, None)
    return lineas

minMaxC = (lines
    .mapPartitionsWithIndex(sin_cabecera)
    .map(lambda line: (
        line.split(",")[1],           
        (int(line.split(",")[3]), int(line.split(",")[3]), 1)                            
    ))
    .reduceByKey(lambda a, b: (
        min(a[0], b[0]), 
        max(a[1], b[1]), 
        a[2] + b[2],
    ))
    )

(minMaxC
    .map(lambda l: f"{l[0]}\t{l[1][0]}, {l[1][1]}, {l[1][2]}")
    .coalesce(1)
    .saveAsTextFile(sys.argv[2]))
