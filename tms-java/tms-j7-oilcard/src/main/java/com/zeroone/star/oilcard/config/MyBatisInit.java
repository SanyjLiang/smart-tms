package com.zeroone.star.oilcard.config;

import org.mybatis.spring.annotation.MapperScan;
import org.springframework.context.annotation.Configuration;

/**
 * <p>
 * 描述：MyBatis 配置，扫描油卡模块 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Configuration
@MapperScan(basePackages = "com.zeroone.star.oilcard.mapper",
        annotationClass = org.apache.ibatis.annotations.Mapper.class,
        markerInterface = com.baomidou.mybatisplus.core.mapper.BaseMapper.class)
public class MyBatisInit {
}
