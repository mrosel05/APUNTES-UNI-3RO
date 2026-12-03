from pyspark.sql import SparkSession
import pyspark.sql.functions as F
import sys

spark = SparkSession.builder.appName("IndInvertido").getOrCreate()

lines = spark.read.csv(sys.argv[1], header=True, 
                       schema= "userId INT, movieId INT, rating FLOAT, `timestamp` LONG")

ind = (lines
    .groupBy("movieId")
    .agg(F.format_number(F.avg("rating"), 1).alias("avgRating"))
    .groupBy("avgRating")
    .agg(F.collect_list("movieId").alias("ids"))
    .orderBy("avgRating")
    .select(F.concat(F.col("avgRating"), F.lit("\t"),
        F.concat(F.lit("["), F.concat_ws(", ", F.col("ids")), F.lit("]"))
    ))
    )

ind.coalesce(1).write.text(sys.argv[2])