while true 
do
	output=$(./codexion 199 2108 100 100 60 17 600 edf 2>&1) 
	if echo "$output" | grep -q "burned out"; then
       	echo "Burn out detected!" break 
else 
	echo "success!"
	fi 
done
