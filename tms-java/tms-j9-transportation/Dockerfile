# 该镜像需要依赖的基础镜像
FROM amazoncorretto:17

# 指定维护者的名字
MAINTAINER 01star

# 将当前 target 目录下的 jar 包复制到 docker 容器中
ADD target/tms-j9-transportation-1.0.0-SNAPSHOT.jar app.jar

# 定义 JVM 参数
ENV JAVA_OPTS="-Xms256m -Xmx256m"
ENV SPRING_ARGS=""

RUN echo "JAVA_OPTS="$JAVA_OPTS

# 设置容器启动执行指令
# 注意：PDF 里 logging.file.path 前面少了 --，实际必须是 --logging.file.path
CMD java $JAVA_OPTS -jar app.jar --logging.file.path=/tmp/logs/spring-boot $SPRING_ARGS
