package com.zeroone.star.tmsShipper.mapper.yyzqmapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.tmsShipper.entity.yiyezhiqiu.MailAddress;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Update;
@Mapper
public interface MailAddressMapper_yyzq extends BaseMapper<MailAddress> {
    /**
     * 逻辑删除邮箱地址
     * @param id 邮箱地址id
     */
    @Update("update t_shipper_mail_address set deleted_flag = 1 where mail_address_id = #{id}")
    int deleteById(Integer id);
}
