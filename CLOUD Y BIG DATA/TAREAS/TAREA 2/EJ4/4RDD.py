from pyspark import SparkConf, SparkContext
import sys

conf = SparkConf().setAppName('IndInvertido')
sc = SparkContext.getOrCreate(conf)

lines = sc.textFile(sys.argv[1])

def sin_cabecera(indice, lineas):
    if indice == 0:
        next(lineas, None)
    return lineas

ind = (lines
    .mapPartitionsWithIndex(sin_cabecera)
    .map(lambda line: (
        line.split(",")[1],           
        (float(line.split(",")[2]), 1)
    ))
    .reduceByKey(lambda a, b: (a[0] + b[0], a[1] + b[1]))
    .map(lambda kv: (f"{kv[1][0] / kv[1][1]:.1f}", [kv[0]])) # (media con 1 decimal, [id]) 
    .reduceByKey(lambda a, b: a + b)                         # Concatenacion   
    .sortByKey()
    )

(ind
    .map(lambda kv: f"{kv[0]}\t[{', '.join(kv[1])}]")
    .saveAsTextFile(sys.argv[2]))
