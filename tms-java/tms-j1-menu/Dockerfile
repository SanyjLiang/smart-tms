FROM amazoncorretto:17

WORKDIR /app
COPY target/tms-j1-menu-1.0.0-SNAPSHOT.jar app.jar

EXPOSE 12001
ENV JAVA_OPTS="-Xms256m -Xmx256m" SPRING_ARGS=""

CMD ["sh", "-c", "exec java $JAVA_OPTS -jar app.jar --logging.file.path=/tmp/logs/spring-boot $SPRING_ARGS"]
