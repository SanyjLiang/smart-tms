package com.zeroone.star.j1.profile;

import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;
import org.springframework.cloud.client.discovery.EnableDiscoveryClient;

/**
 * <p>
 * 描述：个人中心启动类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author MYFeng66
 * @version 1.0.0
 */
@SpringBootApplication
@EnableDiscoveryClient
public class J1ProfileApplication {
    public static void main(String[] args) {
        SpringApplication.run(J1ProfileApplication.class, args);
    }
}
