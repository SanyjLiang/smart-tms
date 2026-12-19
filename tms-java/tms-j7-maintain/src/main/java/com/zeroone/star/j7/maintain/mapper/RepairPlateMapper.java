package com.zeroone.star.j7.maintain.mapper;

import com.github.pagehelper.Page;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.dto.j7.maintain.QueryRepairPlantDTO;
import com.zeroone.star.project.dto.j7.maintain.repairPlantDTO;
import com.zeroone.star.project.vo.j7.maintain.repairPlantVO;
import org.apache.ibatis.annotations.*;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：维修地点 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@Mapper
public interface RepairPlateMapper {
    @Select("SELECT * FROM t_repair_plant WHERE repair_plant_id = #{repairPlantId} AND deleted_flag = 0")
    repairPlantVO getById(@Param("repairPlantId") Long repairPlantId);

    Page<repairPlantVO> PageQuery(@Param("query") QueryRepairPlantDTO query);

    @Insert("INSERT INTO t_repair_plant(repair_plant_name,contact_name,contact_phone,address_area,address_detail,create_user_name,update_user_name,create_time,update_time)" +
            "values (#{repairPlate.repairPlantName},#{repairPlate.contactName},#{repairPlate.contactPhone},#{repairPlate.addressArea},#{repairPlate.addressDetail},#{repairPlate.createUserName},#{repairPlate.updateUserName},#{repairPlate.createTime},#{repairPlate.updateTime})")
    @Options(useGeneratedKeys = true, keyProperty = "repairPlate.repairPlantId")
    void addRepairPlate(@Param("repairPlate") repairPlantVO repairPlate);

    void modifyById(@Param("repairPlantId") Long repairPlantId, @Param("repairPlantDTO") repairPlantDTO repairPlantDTO);

    @Update("UPDATE t_repair_plant SET deleted_flag=1, update_user_name=#{currentUser.username}, update_time=#{now} WHERE repair_plant_id=#{id}")
    void deleteById(@Param("id") Long id, @Param("currentUser") UserDTO currentUser, @Param("now") LocalDateTime now);
}
