package com.zeroone.star.notify.config;

import org.mybatis.spring.annotation.MapperScan;
import org.springframework.context.annotation.ComponentScan;
import org.springframework.context.annotation.Configuration;

/**
 * <p>
 * 描述：初始化 MyBatis，扫描消息通知模块 Mapper 接口，
 * 并加载 tms-common 中的 MybatisPlusConfig（分页插件等）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@Configuration
@ComponentScan("com.zeroone.star.project.config.mybatis")
@MapperScan("com.zeroone.star.notify.mapper")
public class MyBatisInit {
}
