#!/usr/bin/env bash
# 本地启动 tms-j1-profile（个人中心）
#
# 用法：
#   DB_PASS=你的数据库密码 REDIS_PASS=你的redis密码 bash run-local.sh
# 可选环境变量：DB_HOST / DB_PORT / DB_NAME / DB_USER / SP_PORT
#               REDIS_HOST / REDIS_PORT / REDIS_PASS（REDIS_PASS 不填则不带密码连接）
#               REDIS_TIMEOUT（Redis 连接/命令超时，默认 2s，避免降级时请求被阻塞）
#
# 为什么要绕开默认配置：
#   1) tms-common 的 classpath:/config/application.yaml 会从 Nacos（192.168.144.100:8848）
#      拉取 system / data-source / third-services / gateway / key-config 五份配置，
#      本机没有 Nacos。而 spring.config.import 是「每个配置源各自处理」的，
#      命令行覆盖不掉，只能把配置位置限定到 classpath 根，排除 classpath:/config/。
#   2) 数据源、端口等参数因此全部由命令行注入（见下方 --xxx 参数）。
set -e

: "${DB_PASS:?请先指定数据库密码，例如：DB_PASS=yourpass bash run-local.sh}"

DB_HOST="${DB_HOST:-127.0.0.1}"
DB_PORT="${DB_PORT:-3306}"
DB_NAME="${DB_NAME:-zo_tms}"
DB_USER="${DB_USER:-root}"
SP_PORT="${SP_PORT:-10204}"
REDIS_HOST="${REDIS_HOST:-127.0.0.1}"
REDIS_PORT="${REDIS_PORT:-6379}"

# Redis 是带密码的，必须显式注入，否则连接报 NOAUTH：
# 短信验证码会静默降级到本地缓存（流程仍能跑通，但多实例不共享、健康检查为 DOWN）
#
# 超时必须显式调小：Lettuce 默认命令超时 60 秒，Redis 挂掉后每个涉及验证码的请求
# 都要干等一分钟才降级，健康探针同样会卡 60 秒（实测 /actuator/health 耗时 60.09s）。
# 设为 2 秒后，降级与探活都能快速返回，探针也不会因为超时被判定失败。
REDIS_ARGS="--spring.data.redis.host=${REDIS_HOST} --spring.data.redis.port=${REDIS_PORT} \
--spring.data.redis.timeout=${REDIS_TIMEOUT:-2s} --spring.data.redis.connect-timeout=${REDIS_TIMEOUT:-2s}"
if [ -n "${REDIS_PASS:-}" ]; then
  REDIS_ARGS="${REDIS_ARGS} --spring.data.redis.password=${REDIS_PASS}"
fi

# 切到 tms-java（Maven 多模块根目录），脚本本身位于 tms-java/tms-j1-profile/
cd "$(dirname "$0")/.." || exit 1

exec mvn -B -pl tms-j1-profile spring-boot:run \
  -Dspring-boot.run.arguments="\
--spring.config.location=optional:classpath:/ \
--sn.j1-profile=j1-profile \
--sp.j1-profile=${SP_PORT} \
--spring.cloud.nacos.config.enabled=false \
--spring.cloud.nacos.discovery.enabled=false \
--spring.cloud.discovery.enabled=false \
--spring.datasource.driver-class-name=com.mysql.cj.jdbc.Driver \
--spring.datasource.url=jdbc:mysql://${DB_HOST}:${DB_PORT}/${DB_NAME}?useSSL=false&allowPublicKeyRetrieval=true&serverTimezone=Asia/Shanghai&characterEncoding=utf8 \
--spring.datasource.username=${DB_USER} \
--spring.datasource.password=${DB_PASS} \
${REDIS_ARGS}"
