package com.zeroone.star.j8.receivable.config;

import com.baomidou.mybatisplus.core.handlers.MetaObjectHandler;
import org.apache.ibatis.reflection.MetaObject;
import org.springframework.stereotype.Component;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：MyBatis-Plus 公共字段自动填充
 * </p>
 * <p>实体上的 @TableField(fill = ...) 只是声明填充时机，必须由 MetaObjectHandler 真正赋值；
 * 缺了它 MP 会把 create_time / update_time 拼进 INSERT 并绑定 NULL，
 * 而这两列在库里是 NOT NULL，会直接报 Column 'create_time' cannot be null。</p>
 * <p>按团队约定由各业务模块自行配置，本类只在 tms-j8-receivable 内生效；
 * 若后续 tms-common 提供全局填充器，本类需删除，避免 MP 出现多个 MetaObjectHandler。</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
@Component
public class MybatisMetaObjectHandler implements MetaObjectHandler {

    /**
     * 插入时补 create_time 与 update_time
     *
     * @param metaObject 实体元对象
     */
    @Override
    public void insertFill(MetaObject metaObject) {
        LocalDateTime now = LocalDateTime.now();
        strictInsertFill(metaObject, "createTime", LocalDateTime.class, now);
        strictInsertFill(metaObject, "updateTime", LocalDateTime.class, now);
    }

    /**
     * 更新时补 update_time
     *
     * @param metaObject 实体元对象
     */
    @Override
    public void updateFill(MetaObject metaObject) {
        strictUpdateFill(metaObject, "updateTime", LocalDateTime.class, LocalDateTime.now());
    }
}