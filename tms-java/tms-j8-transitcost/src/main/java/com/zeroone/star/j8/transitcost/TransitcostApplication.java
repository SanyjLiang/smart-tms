package com.zeroone.star.j8.transitcost;

import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;
import org.springframework.cloud.client.discovery.EnableDiscoveryClient;

/**
 * <p>
 * 描述：在途费用服务启动入口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author saber
 * @version 1.0.0
 */
@SpringBootApplication
@EnableDiscoveryClient
public class TransitcostApplication {
    public static void main(String[] args) {
        SpringApplication.run(TransitcostApplication.class, args);
    }
}
