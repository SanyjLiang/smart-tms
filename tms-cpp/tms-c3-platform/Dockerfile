# 使用龙蜥23.3
FROM registry.openanolis.cn/openanolis/anolisos:23.3

# 指定作者
MAINTAINER 01xqawei

# 设置时区
ENV TZ=Asia/Shanghai
RUN ln -snf /usr/share/zoneinfo/$TZ /etc/localtime && echo $TZ > /etc/timezone

# 安装依赖
RUN yum -y install openssl-devel libcurl-devel libuuid-devel zlib-devel \
    && yum clean all \
    && rm -rf /var/cache/yum

# 复制可执信息文件
COPY . /app

# 设置工作目录【注意：替换为你的路径】
WORKDIR /app/tms-c3-platform

# 设置启动参数环境变量
ENV NA=101.37.210.74:8848 \
    NU=tms_nacos \
    NP=tms_nacos_password \
    NS=tms-test \
    SP=2632 \
    SN=tms-c3-platform \
    IP=""

# 确保有执行权限【注意：替换成你的路径和可执行文件】
RUN chmod +x /app/tms-c3-platform/run-back.sh && \
    chmod +x /app/tms-c3-platform/run-front.sh && \
    chmod +x /app/tms-c3-platform/tms-c3-platform 2>/dev/null || true

# 运行服务【注意：替换为你的可执行文件】
CMD ["/bin/sh", "-c", "\
    set -e; \
    OPT_SN=\"\"; \
    OPT_IP=\"\"; \
    [ -n \"$SN\" ] && OPT_SN=\"sn=$SN\"; \
    [ -n \"$IP\" ] && OPT_IP=\"ip=$IP\"; \
    exec ./run-front.sh tms-c3-platform \
        na=$NA nu=$NU np=$NP ns=$NS sp=$SP \
        $OPT_SN $OPT_IP \
    "]