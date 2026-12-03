from pyspark.sql import SparkSession
import pyspark.sql.functions as F
import sys

spark = SparkSession.builder.appName("MinMaxCount").getOrCreate()

lines = spark.read.csv(sys.argv[1], header=True, 
                       schema= "user_id STRING, parent_asin STRING, rating FLOAT, `timestamp` LONG")

minMaxC = (lines
    .groupBy("parent_asin")
    .agg(F.min("timestamp").alias("primera"),
         F.max("timestamp").alias("ultima"),
         F.count("*").alias("num"))
    .select(F.concat_ws("\t", F.col("parent_asin"),
            F.concat_ws(", ", F.col("primera"), F.col("ultima"), F.col("num"))))
    )

minMaxC.coalesce(1).write.text(sys.argv[2])