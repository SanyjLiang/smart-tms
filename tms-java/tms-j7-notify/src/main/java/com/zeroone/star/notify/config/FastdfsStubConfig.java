package com.zeroone.star.notify.config;

import com.zeroone.cloud.fastdfs.service.FastdfsClientService;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;

/**
 * FastDFS 占位配置。本阶段为接口设计阶段，无文件存储服务可用，
 * 声明同类型空 Bean 使 fastdfs-spring-boot-starter 的自动配置退避，
 * 支持单服务独立启动。后续接入真实 FastDFS 后可删除本类。
 */
@Configuration
public class FastdfsStubConfig {

    @Bean
    public FastdfsClientService fastdfsClientService() {
        // 占位空实现，本阶段无文件存储业务
        return null;
    }
}
