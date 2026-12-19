FROM public.ecr.aws/amazoncorretto/amazoncorretto:17
MAINTAINER 01star
ADD target/tms-j2-syslog-1.0.0-SNAPSHOT.jar app.jar
ENV TZ=Asia/Shanghai
ENV JAVA_OPTS="-Xms256m -Xmx256m -Duser.timezone=Asia/Shanghai"
ENV SPRING_ARGS=""
RUN echo "JAVA_OPTS=" $JAVA_OPTS
CMD java $JAVA_OPTS -jar app.jar --logging.file.path=/tmp/logs/spring-boot $SPRING_ARGS
