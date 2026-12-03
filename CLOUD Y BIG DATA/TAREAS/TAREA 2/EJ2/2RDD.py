from pyspark import SparkConf, SparkContext
import sys

conf = SparkConf().setAppName('TopK')
sc = SparkContext.getOrCreate(conf)

lines = sc.textFile(sys.argv[1])

def getResource(line):
    tokens = line.split()
    for i in range(len(tokens)):
        if tokens[i] == "\"GET": 
            return tokens[i+1].split('?')[0]
    return None

top = (lines
    .map(getResource)
    .filter(lambda r: r is not None)
    .map(lambda word: (word, 1))
    .reduceByKey(lambda a, b: a + b)
    #.top(100, lambda x: x[1])
    .takeOrdered(100, key=lambda x: (-x[1], x[0])) #TODO asi ordenado
    )

sc.parallelize([f"{r} {c}" for r, c in top], 1).saveAsTextFile(sys.argv[2])
