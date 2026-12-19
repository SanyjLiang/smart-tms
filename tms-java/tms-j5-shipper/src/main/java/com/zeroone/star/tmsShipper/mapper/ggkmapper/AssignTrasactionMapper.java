package com.zeroone.star.tmsShipper.mapper.ggkmapper;
import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.tmsShipper.entity.ggk.tshipper;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import java.util.Date;
@Mapper
public interface AssignTrasactionMapper extends BaseMapper<tshipper> {
}
