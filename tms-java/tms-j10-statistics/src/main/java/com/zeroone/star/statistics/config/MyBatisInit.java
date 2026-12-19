package com.zeroone.star.statistics.config;

import org.mybatis.spring.annotation.MapperScan;
import org.springframework.context.annotation.ComponentScan;
import org.springframework.context.annotation.Configuration;

/**
 * <p>描述：J10 统计模块 MyBatis 配置（只扫描本模块 mapper 包）</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Configuration
@ComponentScan("com.zeroone.star.project.config.mybatis")
@MapperScan("com.zeroone.star.statistics.mapper")
public class MyBatisInit {
}
